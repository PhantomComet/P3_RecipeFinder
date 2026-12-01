#ifndef RECIPE_LOADER_H
#define RECIPE_LOADER_H

// load recipes from the Kaggle Food.com recipes.csv file
// Dataset: https://www.kaggle.com/datasets/irkaal/foodcom-recipes-and-reviews

#include "Recipe.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace loader {

// remove spaces, tabs, and line breaks from both ends
inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";  // string was all whitespace
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// return a lowercase copy so searches ignore case
inline std::string toLower(std::string s) {
    for (char& c : s) {
        c = std::tolower((unsigned char)c);
    }
    return s;
}

// convert text to a number, return false if empty, "NA", or not a number
inline bool parseDouble(const std::string& raw, double& out) {
    std::string t = trim(raw);
    if (t.empty() || t == "NA") {
        return false;
    }
    try {
        out = std::stod(t);
        return true;
    } catch (...) {
        return false;  // stod throws on text that isn't a number
    }
}

// convert times like "PT1H30M" into minutes (90), return -1 if there is no valid time
inline int parseDurationMinutes(const std::string& raw) {
    std::string s = trim(raw);
    if (s.empty() || s[0] != 'P') {
        return -1;
    }

    int total = 0;
    int number = 0;
    bool sawUnit = false;

    for (size_t i = 1; i < s.size(); i++) {
        char c = s[i];
        if (std::isdigit((unsigned char)c)) {
            number = number * 10 + (c - '0');
        } else if (c != 'T') {
            if (c == 'D') total += number * 1440;
            else if (c == 'H') total += number * 60;
            else if (c == 'M') total += number;
            else if (c == 'S') total += number / 60;
            else return -1;
            number = 0;
            sawUnit = true;
        }
    }

    if (!sawUnit) {
        return -1;
    }
    return total;
}

// turn c("Butter", "sugar") into {"butter", "sugar"}
inline std::vector<std::string> parseIngredients(const std::string& raw) {
    std::vector<std::string> result;
    std::string s = trim(raw);
    if (s.empty() || s == "NA" || s == "character(0)") {
        return result;
    }

    size_t pos = 0;
    while (true) {
        size_t open = s.find('"', pos);
        if (open == std::string::npos) break;
        size_t close = s.find('"', open + 1);
        if (close == std::string::npos) break;

        std::string item = trim(s.substr(open + 1, close - open - 1));
        if (!item.empty()) result.push_back(toLower(item));

        pos = close + 1;
    }

    if (result.empty()) {
        result.push_back(toLower(s));
    }
    return result;
}

// read one CSV row char by char, commas and line breaks inside quotes stay in the field
inline bool readCsvRecord(std::istream& in, std::vector<std::string>& fields) {
    fields.clear();
    std::string field;
    bool inQuotes = false;
    bool sawAnything = false;
    char c;

    while (in.get(c)) {
        sawAnything = true;
        if (inQuotes) {
            if (c == '"') {
                if (in.peek() == '"') {
                    field += '"';     // "" inside quotes = one real quote
                    in.get();         // skip the second quote
                } else {
                    inQuotes = false; // closing quote
                }
            } else {
                field += c;           // commas and newlines count as text here
            }
        } else {
            if (c == '"') {
                inQuotes = true;
            } else if (c == ',') {
                fields.push_back(field);
                field.clear();
            } else if (c == '\n') {
                break;                // end of this row
            } else if (c != '\r') {
                field += c;
            }
        }
    }

    if (!sawAnything) {
        return false;                 // nothing left in the file
    }
    fields.push_back(field);          // the last column has no comma after it
    return true;
}

} // namespace loader

// load up to 100,000 recipes, skip rows missing a name, time, or rating
inline std::vector<Recipe> loadRecipes(const std::string& filename, size_t maxRecipes = 100000) {
    std::vector<Recipe> recipes;
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cout << "Could not open \"" << filename << "\".\n";
        return recipes;
    }

    // map each column name in the header row to its position
    std::vector<std::string> fields;
    if (!loader::readCsvRecord(file, fields)) {
        std::cout << "\"" << filename << "\" is empty.\n";
        return recipes;
    }
    std::unordered_map<std::string, size_t> column;
    for (size_t i = 0; i < fields.size(); i++) {
        column[loader::trim(fields[i])] = i;
    }
    if (!column.count("RecipeId") || !column.count("Name") || !column.count("AggregatedRating")) {
        std::cout << "CSV is missing a required column.\n";
        return recipes;
    }

    // return "" if a column is missing or a row is too short
    auto get = [&](const std::string& col) -> std::string {
        auto it = column.find(col);
        if (it == column.end() || it->second >= fields.size()) return "";
        return fields[it->second];
    };

    // read each row and keep the usable ones
    recipes.reserve(maxRecipes);
    size_t rowsRead = 0, skipped = 0;
    while (recipes.size() < maxRecipes && loader::readCsvRecord(file, fields)) {
        rowsRead++;

        std::string name = loader::trim(get("Name"));
        int minutes = loader::parseDurationMinutes(get("TotalTime"));
        if (minutes < 0) minutes = loader::parseDurationMinutes(get("CookTime"));

        double id = 0, rating = 0;
        bool ok = !name.empty() && minutes >= 0
                  && loader::parseDouble(get("RecipeId"), id)
                  && loader::parseDouble(get("AggregatedRating"), rating);
        if (!ok) {
            skipped++;
            continue;
        }

        recipes.push_back({(int)id, name, minutes, rating,
                           loader::parseIngredients(get("RecipeIngredientParts"))});
    }

    std::cout << "Loaded " << recipes.size() << " recipes (read " << rowsRead
              << " rows, skipped " << skipped << " missing time or rating).\n";
    return recipes;
}

#endif

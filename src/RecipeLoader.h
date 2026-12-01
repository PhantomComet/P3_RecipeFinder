#ifndef RECIPE_LOADER_H
#define RECIPE_LOADER_H

// ============================================================================
// RecipeLoader.h  (Sean)
// Loads recipes from the Kaggle Food.com "recipes.csv".
// Dataset: https://www.kaggle.com/datasets/irkaal/foodcom-recipes-and-reviews
//
// Every function below compiles as-is and returns a "nothing" value, so you
// can build after each step. Replace each TODO with real code.
// Test each step with:  g++ -std=c++17 -o test_loader tests/test_loader.cpp && ./test_loader
// ============================================================================

#include "Recipe.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace loader {

// ----------------------------------------------------------------------------
// STEP 2a: trim
// Return `s` without leading/trailing spaces, tabs, \r and \n.
//   trim("  hi \r\n") -> "hi"     trim("   ") -> ""
// Hint: s.find_first_not_of(" \t\r\n") and s.find_last_not_of(...),
//       then substr. Watch out for std::string::npos (all-whitespace string).
// ----------------------------------------------------------------------------
inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";  // string was all whitespace
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// ----------------------------------------------------------------------------
// STEP 2b: toLower
// Return a lowercase copy.   toLower("Chicken BREAST") -> "chicken breast"
// Hint: loop over the chars (or std::transform) with std::tolower.
//       Cast each char to unsigned char before calling tolower.
// ----------------------------------------------------------------------------
inline std::string toLower(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

// ----------------------------------------------------------------------------
// STEP 2c: parseDouble
// Turn text into a double. Return true on success and put the value in `out`.
// Return false for "", "NA", or anything that isn't a number.
//   "4.5" -> true, out = 4.5      "NA" -> false      "" -> false
// Hint: trim first, check for "" / "NA", then std::stod inside try/catch.
// The loader uses this for RecipeId and AggregatedRating.
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// STEP 3: parseDurationMinutes
// Times in the dataset are ISO-8601 durations. Convert to whole minutes.
//   "PT45M" -> 45     "PT1H30M" -> 90     "PT24H45M" -> 1485
//   "P1DT2H" -> 1560 (1 day + 2 hours)    "PT30S" -> 0
//   "" / "NA" / garbage -> -1   (means "no time")
//
// Algorithm:
//   - trim; if empty or it doesn't start with 'P' -> return -1
//   - walk the characters after 'P', building up a number from digits
//   - skip 'T' (it just separates days from hours)
//   - when you hit a unit letter, add number * (D=1440, H=60, M=1, S=1/60)
//     to the total, then reset number to 0
//   - any other character -> return -1
//   - if no unit was ever seen -> return -1
// ----------------------------------------------------------------------------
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
        if (std::isdigit(static_cast<unsigned char>(c))) {
            number = number * 10 + (c - '0');   
        } else if (c == 'T') {
            continue;                           
        } else if (c == 'D') {
            total += number * 1440;
            number = 0;
            sawUnit = true;
        } else if (c == 'H') {
            total += number * 60;
            number = 0;
            sawUnit = true;
        } else if (c == 'M') {
            total += number;
            number = 0;
            sawUnit = true;
        } else if (c == 'S') {
            total += number / 60;
            number = 0;
            sawUnit = true;
        } else {
            return -1;                          
        }
    }

    if (!sawUnit) {
        return -1;                              
    }
    return total;
}

// ----------------------------------------------------------------------------
// STEP 4: parseIngredients
// The RecipeIngredientParts column is stored R-style:
//   c("blueberries", "granulated sugar", "lemon juice")
// A recipe with one ingredient can look like:   "butter"   (no c(...))
// No ingredients:  "" or "NA" or "character(0)"
//
// Return each ingredient lowercased and trimmed:
//   {"blueberries", "granulated sugar", "lemon juice"}
//
// Algorithm:
//   - trim; return {} for "", "NA", "character(0)"
//   - repeatedly find the next '"', then the '"' after it; the text between
//     them is one ingredient. Continue searching after the closing quote.
//   - if you found no quotes at all, the whole field is one ingredient
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// STEP 5: readCsvRecord   (the trickiest step)
// Read ONE CSV record from `in` into `fields` (one string per column).
// Return false when there is nothing left to read.
//
// Why not getline + split on ','?  Because the Description column looks like:
//     "Tasty, and ""easy"" to make.
//      Second line of the description."
// A quoted field can contain commas, newlines, and "" (an escaped quote).
//
// Algorithm: read one char at a time with in.get(c), keeping a bool inQuotes
//   NOT in quotes:
//     '"'  -> inQuotes = true
//     ','  -> push the current field, start a new one
//     '\n' -> end of record: stop reading
//     '\r' -> ignore (Windows line endings)
//     else -> append to current field
//   IN quotes:
//     '"'  -> if in.peek() is also '"': append one '"' and consume it (in.get())
//             otherwise: inQuotes = false (closing quote)
//     else -> append (this includes commas and newlines!)
//   After the loop: if you read zero characters, return false.
//   Otherwise push the last field and return true.
// Remember to fields.clear() at the start.
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// STEP 6: loadRecipes
// Open the CSV and return up to maxRecipes usable recipes.
//
// Columns you need (find them by NAME from the header row; don't hard-code
// positions):
//   RecipeId, Name, TotalTime, CookTime, AggregatedRating, RecipeIngredientParts
//
// Algorithm:
//   1. Open with std::ifstream. If it fails, print a message and return {}.
//   2. readCsvRecord the header row. Build an unordered_map<string,size_t>
//      from column name -> index. (Trim each name. The first name may start
//      with a UTF-8 BOM "\xEF\xBB\xBF"; strip it if present.)
//   3. If RecipeId / Name / AggregatedRating are missing, or BOTH TotalTime and
//      CookTime are missing, print which one and return {}.
//   4. Loop: while (recipes.size() < maxRecipes && readCsvRecord(file, fields))
//        - name    = trim(fields[col["Name"]])
//        - minutes = parseDurationMinutes(TotalTime); if < 0 try CookTime
//        - id      = parseDouble(RecipeId)
//        - rating  = parseDouble(AggregatedRating)
//        - if name is empty, minutes < 0, or either parse fails -> skip the row
//          (count it as skipped)
//        - otherwise build a Recipe (ingredients = parseIngredients(...))
//          and push_back
//      Careful: a short/broken row can have fewer fields than the header, so
//      check index < fields.size() before indexing. (A small lambda
//      `get("Name")` that returns "" when missing keeps this tidy.)
//   5. Print "Loaded X recipes (read Y rows, skipped Z ...)" and return.
//
// Tip: recipes.reserve(maxRecipes) up front avoids repeated reallocations.
// ----------------------------------------------------------------------------
inline std::vector<Recipe> loadRecipes(const std::string& filename, size_t maxRecipes = 100000) {
    std::vector<Recipe> recipes;
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cout << "Could not open \"" << filename << "\".\n";
        return recipes;
    }

    // 1. Header row -> map of column name to index
    std::vector<std::string> fields;
    if (!loader::readCsvRecord(file, fields)) {
        std::cout << "\"" << filename << "\" is empty.\n";
        return recipes;
    }
    std::unordered_map<std::string, size_t> column;
    for (size_t i = 0; i < fields.size(); i++) {
        std::string name = loader::trim(fields[i]);
        if (i == 0 && name.rfind("\xEF\xBB\xBF", 0) == 0) {
            name = name.substr(3);    // strip invisible BOM some CSVs start with
        }
        column[name] = i;
    }
    if (!column.count("RecipeId") || !column.count("Name") || !column.count("AggregatedRating")) {
        std::cout << "CSV is missing a required column.\n";
        return recipes;
    }

    // Safe lookup: "" if the column is missing or the row is short
    auto get = [&](const std::string& col) -> std::string {
        auto it = column.find(col);
        if (it == column.end() || it->second >= fields.size()) return "";
        return fields[it->second];
    };

    // 2. Read rows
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

        Recipe r;
        r.id = static_cast<int>(id);
        r.name = name;
        r.cookingTime = minutes;
        r.rating = rating;
        r.ingredients = loader::parseIngredients(get("RecipeIngredientParts"));
        recipes.push_back(r);
    }

    std::cout << "Loaded " << recipes.size() << " recipes (read " << rowsRead
              << " rows, skipped " << skipped << " missing time or rating).\n";
    return recipes;
}

#endif

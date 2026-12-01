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
    // TODO
    (void)raw;
    return {};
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
    // TODO
    (void)in;
    fields.clear();
    return false;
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
    // TODO
    (void)filename; (void)maxRecipes;
    std::cout << "loadRecipes not written yet (STEP 6)\n";
    return recipes;
}

#endif

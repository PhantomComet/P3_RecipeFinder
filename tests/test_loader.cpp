// Step-by-step checker for RecipeLoader.h
// Build + run from the repo root:
//   g++ -std=c++17 -o test_loader tests/test_loader.cpp && ./test_loader
// Steps you haven't written yet will show FAIL. That's expected.
// (Needs STEP 1 done first, because it uses Recipe::ingredients.)

#include "../src/RecipeLoader.h"

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static int passed = 0, failed = 0;

static void check(bool ok, const std::string& what) {
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << what << "\n";
    (ok ? passed : failed)++;
}

static std::string show(const std::vector<std::string>& v) {
    std::string s = "{";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ", " : "") + ("\"" + v[i] + "\"");
    return s + "}";
}

int main() {
    using namespace loader;

    std::cout << "\nSTEP 2: trim / toLower / parseDouble\n";
    check(trim("  hi \r\n") == "hi", "trim(\"  hi \\r\\n\") == \"hi\"");
    check(trim("   ").empty(), "trim of all spaces is empty");
    check(toLower("Chicken BREAST") == "chicken breast", "toLower");
    double d = 0;
    check(parseDouble("4.5", d) && std::fabs(d - 4.5) < 1e-9, "parseDouble(\"4.5\") -> 4.5");
    check(!parseDouble("NA", d), "parseDouble(\"NA\") fails");
    check(!parseDouble("", d), "parseDouble(\"\") fails");
    check(!parseDouble("abc", d), "parseDouble(\"abc\") fails");

    std::cout << "\nSTEP 3: parseDurationMinutes\n";
    check(parseDurationMinutes("PT45M") == 45, "PT45M -> 45");
    check(parseDurationMinutes("PT1H30M") == 90, "PT1H30M -> 90");
    check(parseDurationMinutes("PT24H45M") == 1485, "PT24H45M -> 1485");
    check(parseDurationMinutes("P1DT2H") == 1560, "P1DT2H -> 1560");
    check(parseDurationMinutes("") == -1, "\"\" -> -1");
    check(parseDurationMinutes("NA") == -1, "NA -> -1");
    check(parseDurationMinutes("PT") == -1, "PT (no units) -> -1");

    std::cout << "\nSTEP 4: parseIngredients\n";
    auto ing = parseIngredients("c(\"Blueberries\", \"granulated sugar\", \"lemon juice\")");
    check(ing == std::vector<std::string>{"blueberries", "granulated sugar", "lemon juice"},
          "c(...) list -> " + show(ing));
    ing = parseIngredients("\"butter\"");
    check(ing == std::vector<std::string>{"butter"}, "single \"butter\" -> " + show(ing));
    check(parseIngredients("character(0)").empty(), "character(0) -> {}");
    check(parseIngredients("NA").empty(), "NA -> {}");

    std::cout << "\nSTEP 5: readCsvRecord\n";
    std::istringstream csv(
        "a,b,c\r\n"
        "1,\"has, comma\",\"say \"\"hi\"\"\"\n"
        "2,\"two\nlines\",x\n");
    std::vector<std::string> f;
    bool ok = readCsvRecord(csv, f);
    check(ok && f == std::vector<std::string>{"a", "b", "c"}, "header row + \\r\\n -> " + show(f));
    ok = readCsvRecord(csv, f);
    check(ok && f == std::vector<std::string>{"1", "has, comma", "say \"hi\""},
          "quoted comma + escaped quotes -> " + show(f));
    ok = readCsvRecord(csv, f);
    check(ok && f.size() == 3 && f[1] == "two\nlines", "newline inside quotes stays in one field");
    check(!readCsvRecord(csv, f), "returns false at end of file");

    std::cout << "\nSTEP 6: loadRecipes(tests/sample_recipes.csv)\n";
    std::vector<Recipe> r = loadRecipes("tests/sample_recipes.csv");
    // 8 rows: "No Rating Cake" (rating NA) and "Mystery Dish" (no time) get skipped
    check(r.size() == 6, "loads 6 of 8 rows (got " + std::to_string(r.size()) + ")");
    if (r.size() == 6) {
        check(r[0].id == 38 && r[0].name == "Low-Fat Berry Blue Frozen Dessert", "first recipe id + name");
        check(r[0].cookingTime == 1485 && std::fabs(r[0].rating - 4.5) < 1e-9, "first recipe time 1485, rating 4.5");
        check(r[0].ingredients.size() == 4, "first recipe has 4 ingredients");
        check(r[3].name == "Simple Butter" && r[3].cookingTime == 2, "empty CookTime still uses TotalTime");
        check(r[3].ingredients == std::vector<std::string>{"butter"}, "single ingredient row");
        check(r[5].name == "Overnight Oats" && r[5].cookingTime == 1560, "P1DT2H row -> 1560 min");
    }

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}

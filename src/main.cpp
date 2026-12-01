#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>

#include <fstream>
#include <sstream>


// STEP 1 (Sean): the Recipe struct moved to Recipe.h so the loader can use it too
#include "Recipe.h"
#include "RecipeLoader.h"

// quick sort

void quickSortByTime(std::vector<Recipe>& arr, int low, int high) {
    if (high <= low) return;

    int pivot = arr[low + (high - low) / 2].cookingTime;
    int lt = low;
    int gt = high;
    int i = low;

    while (i <= gt) {
        if (arr[i].cookingTime < pivot) {
            std::swap(arr[lt++], arr[i++]);
        } else if (arr[i].cookingTime > pivot) {
            std::swap(arr[i], arr[gt--]);
        } else {
            i++;
        }
    }

    quickSortByTime(arr, low, lt - 1);
    quickSortByTime(arr, gt + 1, high);
}

void quickSortByRating(std::vector<Recipe>& arr, int low, int high) {
    if (high <= low) return;

    double pivot = arr[low + (high - low) / 2].rating;
    int lt = low;
    int gt = high;
    int i = low;

    while (i <= gt) {
        if (arr[i].rating > pivot) {
            std::swap(arr[lt++], arr[i++]);
        } else if (arr[i].rating < pivot) {
            std::swap(arr[i], arr[gt--]);
        } else {
            i++;
        }
    }

    quickSortByRating(arr, low, lt - 1);
    quickSortByRating(arr, gt + 1, high);
}


// (Sean) Isabel's placeholder loadRecipes / displayMenu / printTop5 were removed here.
// The real versions are in RecipeLoader.h and the MENU section at the bottom of this file.


//I did a place holder for Logan merge sort (Placeholder)
void mergeByTime(std::vector<Recipe>& arr, int left, int mid, int right) {
    std::vector<Recipe> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        if (arr[i].cookingTime <= arr[j].cookingTime) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];

    for (int m = 0; m < k; m++) arr[left + m] = temp[m];
}

void mergeSortByTime(std::vector<Recipe>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortByTime(arr, left, mid);
    mergeSortByTime(arr, mid + 1, right);
    mergeByTime(arr, left, mid, right);
}

void mergeByRating(std::vector<Recipe>& arr, int left, int mid, int right) {
    std::vector<Recipe> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        if (arr[i].rating >= arr[j].rating) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];

    for (int m = 0; m < k; m++) arr[left + m] = temp[m];
}

void mergeSortByRating(std::vector<Recipe>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortByRating(arr, left, mid);
    mergeSortByRating(arr, mid + 1, right);
    mergeByRating(arr, left, mid, right);
}


// ============================================================================
// MENU + SEARCH  (Sean)
// Everything below is yours. Each function compiles as a stub, so you can
// build after every step:   g++ -std=c++17 -o recipefinder src/main.cpp
// ============================================================================

enum class SortKey { Time, Rating };
enum class Algorithm { Quick, Merge };

// ----------------------------------------------------------------------------
// STEP 7a: readChoice
// Read a WHOLE line with std::getline(std::cin, line) and turn it into an int.
// If it isn't a number in [low, high], print
//   "Please enter a number from <low> to <high>: "
// and ask again (loop).
// If getline fails (EOF), return `high` so the program can't loop forever.
//
// Why getline instead of `std::cin >> choice`? With cin >>, typing "abc"
// puts cin in a fail state and the menu loops forever, and mixing >> with
// getline leaves a stray '\n' that skips the next search prompt.
// Hint: std::stoi inside try/catch; use loader::trim on the line first.
// ----------------------------------------------------------------------------
int readChoice(int low, int high) {
    std::string line;
    while (true) {
        if (!std::getline(std::cin, line)) return high;
        try {
            int value = std::stoi(loader::trim(line));
            if (value >= low && value <= high) return value;
        } catch (...) {
        }
        std::cout << "Please enter a number from " << low << " to " << high << ": ";
    }
}

// ----------------------------------------------------------------------------
// STEP 7b: readLine
// Print `prompt`, read one line with getline, return it trimmed.
// ----------------------------------------------------------------------------
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return loader::trim(line);
}

// ----------------------------------------------------------------------------
// STEP 7c: displayMenu
// Print the main menu:
//   ========== RECIPE FINDER ==========
//   1. Search recipes by name
//   2. Search recipes by ingredient(s)
//   3. Browse all recipes
//   4. Compare Quick Sort vs Merge Sort
//   5. Exit
//   Enter your choice:
// ----------------------------------------------------------------------------
void displayMenu() {
    std::cout << "\n========== RECIPE FINDER ==========\n"
              << "1. Search recipes by name\n"
              << "2. Search recipes by ingredient(s)\n"
              << "3. Browse all recipes\n"
              << "4. Compare Quick Sort vs Merge Sort\n"
              << "5. Exit\n"
              << "Enter your choice: ";
}

// ----------------------------------------------------------------------------
// STEP 8a: searchByName
// Return every recipe whose name CONTAINS `query`, ignoring case.
//   "lemon" matches "Best Lemonade" and "Lemon Bars".
// Algorithm: lowercase the query once; for each recipe, lowercase its name
// and check name.find(q) != std::string::npos.
// Big-O for report: O(n * s), n = recipes, s = name length
// ----------------------------------------------------------------------------
std::vector<Recipe> searchByName(const std::vector<Recipe>& recipes, const std::string& query) {
    std::vector<Recipe> results;
    std::string q = loader::toLower(query);
    for (const Recipe& r : recipes) {
        if (loader::toLower(r.name).find(q) != std::string::npos) {
            results.push_back(r);
        }
    }
    return results;
}

// ----------------------------------------------------------------------------
// STEP 8b: searchByIngredients
// `query` is comma separated, e.g. "chicken, garlic".
// Return recipes that contain EVERY wanted ingredient. Partial matches count:
// "chicken" matches the ingredient "chicken breasts".
//
// Algorithm:
//   1. Split the query on ',' (std::stringstream + getline(ss, item, ',')),
//      trim + lowercase each piece, skip empty pieces -> vector `wanted`.
//      If `wanted` is empty, return {}.
//   2. For each recipe: for each wanted w, check whether ANY of
//      recipe.ingredients contains w. If one w isn't found, the recipe fails.
//      (Ingredients are already lowercase from parseIngredients.)
// Big-O for report: O(n * k * m), k = wanted ingredients, m = ingredients per recipe
// ----------------------------------------------------------------------------
std::vector<Recipe> searchByIngredients(const std::vector<Recipe>& recipes, const std::string& query) {
    std::vector<std::string> wanted;
    std::stringstream ss(query);
    std::string item;
    while (std::getline(ss, item, ',')) {
        item = loader::toLower(loader::trim(item));
        if (!item.empty()) wanted.push_back(item);
    }

    std::vector<Recipe> results;
    if (wanted.empty()) return results;

    for (const Recipe& r : recipes) {
        bool hasAll = true;
        for (const std::string& w : wanted) {
            bool found = false;
            for (const std::string& ing : r.ingredients) {
                if (ing.find(w) != std::string::npos) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                hasAll = false;
                break;
            }
        }
        if (hasAll) results.push_back(r);
    }
    return results;
}

// ----------------------------------------------------------------------------
// STEP 9a: timedSort
// Sort `data` in place with the chosen algorithm + key and return the time it
// took in milliseconds.
// Calls INTO teammates' code (names must match exactly):
//   Isabel: quickSortByTime(data, 0, last)   quickSortByRating(data, 0, last)
//   Logan:  mergeSortByTime(data, 0, last)   mergeSortByRating(data, 0, last)
// where last = (int)data.size() - 1   (cast BEFORE subtracting: size_t 0 - 1
// wraps around to a huge number).
// Timing: same pattern Isabel used in her case 1, with
//   std::chrono::high_resolution_clock::now() before/after, and
//   std::chrono::duration<double, std::milli>(end - start).count()
// ----------------------------------------------------------------------------
double timedSort(std::vector<Recipe>& data, SortKey key, Algorithm algo) {
    int last = static_cast<int>(data.size()) - 1;
    auto start = std::chrono::high_resolution_clock::now();

    if (algo == Algorithm::Quick) {
        if (key == SortKey::Time) quickSortByTime(data, 0, last);
        else quickSortByRating(data, 0, last);
    } else {
        if (key == SortKey::Time) mergeSortByTime(data, 0, last);
        else mergeSortByRating(data, 0, last);
    }

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

// ----------------------------------------------------------------------------
// STEP 9b: printRecipes
// Print recipes[start] .. recipes[start + count - 1] (stop early at the end):
//   12. Garlic Chicken Bake
//      Time: 55 min | Rating: 4 | Ingredients: chicken thighs, garlic, olive oil
// Number from start+1. Show at most 5 ingredients, then ", ..." if there are more.
// ----------------------------------------------------------------------------
void printRecipes(const std::vector<Recipe>& recipes, size_t start, size_t count) {
    for (size_t i = start; i < start + count && i < recipes.size(); i++) {
        const Recipe& r = recipes[i];
        std::cout << "  " << (i + 1) << ". " << r.name << "\n"
                  << "     Time: " << r.cookingTime << " min | Rating: " << r.rating;
        if (!r.ingredients.empty()) {
            std::cout << " | Ingredients: ";
            size_t shown = std::min<size_t>(r.ingredients.size(), 5);
            for (size_t j = 0; j < shown; j++) {
                std::cout << r.ingredients[j] << (j + 1 < shown ? ", " : "");
            }
            if (r.ingredients.size() > shown) std::cout << ", ...";
        }
        std::cout << "\n";
    }
}

// ----------------------------------------------------------------------------
// STEP 9c: sortAndShow
// Used after a search and for "browse all".
//   1. If results is empty: print "No recipes matched." and return.
//   2. Print "<N> recipe(s) found."
//   3. Ask Sort by: 1. Cook time (fastest first)  2. Rating (highest first)
//   4. Ask Algorithm: 1. Quick Sort  2. Merge Sort
//   5. Copy `results` (don't sort the caller's vector), call timedSort,
//      print "<Quick Sort|Merge Sort> sorted N recipes in X ms"
//   6. Page through 10 at a time with printRecipes. After each page (if
//      more remain) ask "1. Show next 10  2. Back to main menu".
// ----------------------------------------------------------------------------
void sortAndShow(const std::vector<Recipe>& results) {
    if (results.empty()) {
        std::cout << "\nNo recipes matched.\n";
        return;
    }
    std::cout << "\n" << results.size() << " recipe(s) found.\n";

    std::cout << "\nSort by:\n  1. Cook time (fastest first)\n  2. Rating (highest first)\nChoice: ";
    SortKey key = readChoice(1, 2) == 1 ? SortKey::Time : SortKey::Rating;

    std::cout << "\nAlgorithm:\n  1. Quick Sort\n  2. Merge Sort\nChoice: ";
    Algorithm algo = readChoice(1, 2) == 1 ? Algorithm::Quick : Algorithm::Merge;

    std::vector<Recipe> sorted = results;
    double ms = timedSort(sorted, key, algo);
    std::cout << "\n" << (algo == Algorithm::Quick ? "Quick Sort" : "Merge Sort")
              << " sorted " << sorted.size() << " recipes in " << ms << " ms\n\n";

    const size_t pageSize = 10;
    size_t shown = 0;
    while (shown < sorted.size()) {
        printRecipes(sorted, shown, pageSize);
        shown = std::min(shown + pageSize, sorted.size());
        if (shown >= sorted.size()) break;
        std::cout << "\n  1. Show next " << pageSize << "\n  2. Back to main menu\nChoice: ";
        if (readChoice(1, 2) == 2) break;
        std::cout << "\n";
    }
}

// ----------------------------------------------------------------------------
// STEP 10: compareAlgorithms
// For each key (Time, then Rating):
//   make TWO copies of `recipes`, timedSort one with Quick and one with Merge,
//   print both times and which was faster.
// Identical copies keep the comparison fair. This is what Isabel's old
// case 3 did; you're just reusing timedSort.
// ----------------------------------------------------------------------------
void compareAlgorithms(const std::vector<Recipe>& recipes) {
    std::cout << "\nComparing on " << recipes.size() << " recipes (identical copies for each run)\n";
    const SortKey keys[] = {SortKey::Time, SortKey::Rating};
    for (SortKey key : keys) {
        std::vector<Recipe> forQuick = recipes;
        std::vector<Recipe> forMerge = recipes;
        double qs = timedSort(forQuick, key, Algorithm::Quick);
        double ms = timedSort(forMerge, key, Algorithm::Merge);
        std::cout << "\n  By " << (key == SortKey::Time ? "cook time" : "rating") << ":\n"
                  << "    Quick Sort: " << qs << " ms\n"
                  << "    Merge Sort: " << ms << " ms\n"
                  << "    Faster: " << (qs <= ms ? "Quick Sort" : "Merge Sort") << "\n";
    }
}

// ----------------------------------------------------------------------------
// STEP 7d: main
// 1. path = argv[1] if given, else "data/recipes.csv"
// 2. recipes = loadRecipes(path)
// 3. While recipes is empty: readLine("Enter the path to recipes.csv (or press
//    Enter to quit): "); empty answer -> return 1; else try loadRecipes again.
// 4. Menu loop: displayMenu(); choice = readChoice(1, 5); 5 -> break.
//      1 -> q = readLine("Recipe name contains: "); sortAndShow(searchByName(recipes, q))
//      2 -> q = readLine("Ingredients (comma separated, e.g. chicken, garlic): ");
//           sortAndShow(searchByIngredients(recipes, q))
//      3 -> sortAndShow(recipes)
//      4 -> compareAlgorithms(recipes)
// 5. Print "Goodbye!" and return 0.
// ----------------------------------------------------------------------------
int main(int argc, char* argv[]) {
    std::string path = argc > 1 ? argv[1] : "data/recipes.csv";
    std::cout << "Loading recipes from " << path << " ...\n";
    std::vector<Recipe> recipes = loadRecipes(path);

    while (recipes.empty()) {
        path = readLine("Enter the path to recipes.csv (or press Enter to quit): ");
        if (path.empty()) return 1;
        recipes = loadRecipes(path);
    }

    while (true) {
        displayMenu();
        int choice = readChoice(1, 5);
        if (choice == 5) break;

        switch (choice) {
            case 1: {
                std::string q = readLine("Recipe name contains: ");
                sortAndShow(searchByName(recipes, q));
                break;
            }
            case 2: {
                std::string q = readLine("Ingredients (comma separated, e.g. chicken, garlic): ");
                sortAndShow(searchByIngredients(recipes, q));
                break;
            }
            case 3:
                sortAndShow(recipes);
                break;
            case 4:
                compareAlgorithms(recipes);
                break;
        }
    }

    std::cout << "\nGoodbye!\n";
    return 0;
}

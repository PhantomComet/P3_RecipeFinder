#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>

#include <fstream>
#include <sstream>


// Recipe struct is in Recipe.h, CSV loader is in RecipeLoader.h (Sean)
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


// real loader and menu replace the placeholders (menu is at the bottom of this file)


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


// ============================== Menu and search (Sean) ==============================

enum class SortKey { Time, Rating };
enum class Algorithm { Quick, Merge };

// read a whole line, keep asking until the number is in range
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

// print a prompt and return the trimmed input
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return loader::trim(line);
}

// print the main menu
void displayMenu() {
    std::cout << "\n========== RECIPE FINDER ==========\n"
              << "1. Search recipes by name\n"
              << "2. Search recipes by ingredient(s)\n"
              << "3. Browse all recipes\n"
              << "4. Compare Quick Sort vs Merge Sort\n"
              << "5. Exit\n"
              << "Enter your choice: ";
}

// return recipes whose name contains the search text, ignoring case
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

// true if any of the recipe's ingredients contains the word
bool hasIngredient(const Recipe& r, const std::string& word) {
    for (const std::string& ing : r.ingredients) {
        if (ing.find(word) != std::string::npos) return true;
    }
    return false;
}

// split the search on commas, return recipes that contain every ingredient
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
            if (!hasIngredient(r, w)) {
                hasAll = false;
                break;
            }
        }
        if (hasAll) results.push_back(r);
    }
    return results;
}

// run quick sort or merge sort on the chosen field, return the time in ms
double timedSort(std::vector<Recipe>& data, SortKey key, Algorithm algo) {
    int last = (int)data.size() - 1;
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

// print recipes with time, rating, and up to 5 ingredients
void printRecipes(const std::vector<Recipe>& recipes, size_t start, size_t count) {
    for (size_t i = start; i < start + count && i < recipes.size(); i++) {
        const Recipe& r = recipes[i];
        std::cout << "  " << (i + 1) << ". " << r.name << "\n"
                  << "     Time: " << r.cookingTime << " min | Rating: " << r.rating;
        for (size_t j = 0; j < r.ingredients.size() && j < 5; j++) {
            std::cout << (j == 0 ? " | Ingredients: " : ", ") << r.ingredients[j];
        }
        if (r.ingredients.size() > 5) std::cout << ", ...";
        std::cout << "\n";
    }
}

// ask how to sort, sort a copy, show the time, print 10 at a time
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

    for (size_t shown = 0; shown < sorted.size(); shown += 10) {
        printRecipes(sorted, shown, 10);
        if (shown + 10 >= sorted.size()) break;
        std::cout << "\n  1. Show next 10\n  2. Back to main menu\nChoice: ";
        if (readChoice(1, 2) == 2) break;
        std::cout << "\n";
    }
}

// sort identical copies with both algorithms and compare the times
void compareAlgorithms(const std::vector<Recipe>& recipes) {
    std::cout << "\nComparing on " << recipes.size() << " recipes\n";
    for (SortKey key : {SortKey::Time, SortKey::Rating}) {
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

// load the recipes and run the menu until Exit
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

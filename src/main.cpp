#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>

#include <fstream>
#include <sstream>


// quick sort
struct Recipe {
    int id;
    std::string name;
    int cookingTime;
    double rating;
};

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


//I did a place holder for sean's parts

std::vector<Recipe> loadRecipes(const std::string& filename) {
    std::vector<Recipe> recipes;
    
    std::cout << "Generating mock recipes\n";

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> timeDist(5, 180);
    std::uniform_real_distribution<> ratingDist(1.0, 5.0);

    recipes.reserve(100000);
    for (int i = 0; i < 100000; i++) {
        recipes.push_back({i, "Recipe_" + std::to_string(i), timeDist(gen), ratingDist(gen)});
    }

    return recipes;
}

// Sean part menu (placeholder) Sean will build the real menu

void displayMenu() {
    std::cout << "\nRECIPE FINDER (Test Menu)\n";
    std::cout << "                                        \n";
    std::cout << "1. Sort by Cook Time (Quick Sort)\n";
    std::cout << "2. Sort by Rating (Quick Sort)\n";
    std::cout << "3. Compare Sorting Algorithms\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter your choice: ";
}

void printTop5(const std::vector<Recipe>& recipes, const std::string& label) {
    std::cout << "\nTop 5 by " << label << ":\n";
    for (int i = 0; i < 5 && i < (int)recipes.size(); i++) {
        std::cout << "  " << recipes[i].name
                  << " | Time: " << recipes[i].cookingTime << " min"
                  << " | Rating: " << recipes[i].rating << "\n";
    }
}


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


//back to my parts

int main() {
    std::cout << "Quick Sort Testing\n" << std::endl;

    // load data (currently the placeholder, will be real CSV later)
    std::vector<Recipe> recipes = loadRecipes("recipes.csv");

    if (recipes.empty()) {
        std::cout << "No data loaded. Exit.\n";
        return 1;
    }

    // run Sean's menu loop, which calls my sort functions
    int choice = 0;
    while (choice != 4) {
        displayMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: {
                auto startTime = std::chrono::high_resolution_clock::now();
                quickSortByTime(recipes, 0, recipes.size() - 1);
                auto endTime = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double, std::milli> timeTaken = endTime - startTime;

                std::cout << "\nQuick Sort by Cooking Time took "
                          << timeTaken.count() << " ms\n";
                printTop5(recipes, "Cook Time (fastest first)");
                break;
            }
            case 2: {
                auto startTime = std::chrono::high_resolution_clock::now();
                quickSortByRating(recipes, 0, recipes.size() - 1);
                auto endTime = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double, std::milli> timeTaken = endTime - startTime;

                std::cout << "\nQuick Sort by Rating took "
                          << timeTaken.count() << " ms\n";
                printTop5(recipes, "Rating (highest first)");
                break;
            }
            case 3: {
                std::vector<Recipe> dataForQuickSort = recipes;
                std::vector<Recipe> dataForMergeSort = recipes;
                std::cout << "\nComparing by Cooking Time\n";

                auto qsStart = std::chrono::high_resolution_clock::now();
                quickSortByTime(dataForQuickSort, 0, dataForQuickSort.size() - 1);
                auto qsEnd = std::chrono::high_resolution_clock::now();
                double qsTime = std::chrono::duration<double, std::milli>(qsEnd - qsStart).count();

                auto msStart = std::chrono::high_resolution_clock::now();
                mergeSortByTime(dataForMergeSort, 0, dataForMergeSort.size() - 1);
                auto msEnd = std::chrono::high_resolution_clock::now();
                double msTime = std::chrono::duration<double, std::milli>(msEnd - msStart).count();

                std::cout << "Quick Sort (Time):  " << qsTime << " ms\n";
                std::cout << "Merge Sort (Time):  " << msTime << " ms\n";

                std::cout << "\nComparing by Rating\n";

                qsStart = std::chrono::high_resolution_clock::now();
                quickSortByRating(dataForQuickSort, 0, dataForQuickSort.size() - 1);
                qsEnd = std::chrono::high_resolution_clock::now();
                qsTime = std::chrono::duration<double, std::milli>(qsEnd - qsStart).count();

                msStart = std::chrono::high_resolution_clock::now();
                mergeSortByRating(dataForMergeSort, 0, dataForMergeSort.size() - 1);
                msEnd = std::chrono::high_resolution_clock::now();
                msTime = std::chrono::duration<double, std::milli>(msEnd - msStart).count();

                std::cout << "Quick Sort (Rating): " << qsTime << " ms\n";
                std::cout << "Merge Sort (Rating): " << msTime << " ms\n";
                break;
            }
            default:
                std::cout << "Try again\n";
        }
    }

    std::cout << "\nTesting Complete" << std::endl;
    return 0;
}
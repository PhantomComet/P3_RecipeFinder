
#ifndef MERGESORT_H
#define MERGESORT_H

#include <vector>
#include "Recipe.h"

inline void mergeRecipes(std::vector<Recipe>& recipes, int left,
                         int mid, int right, bool sortByRating) {

    std::vector<Recipe> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {

        bool takeLeft;

        if (sortByRating) {
            takeLeft = recipes[i].rating >= recipes[j].rating;
        }
        else {
            takeLeft = recipes[i].cookingTime <= recipes[j].cookingTime;
        }

        if (takeLeft) {
            temp.push_back(recipes[i]);
            i++;
        }
        else {
            temp.push_back(recipes[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(recipes[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(recipes[j]);
        j++;
    }

    for (int k = 0; k < static_cast<int>(temp.size()); k++) {
        recipes[left + k] = temp[k];
    }
}

inline void mergeSort(std::vector<Recipe>& recipes, int left,
                      int right, bool sortByRating = false) {

    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(recipes, left, mid, sortByRating);
    mergeSort(recipes, mid + 1, right, sortByRating);

    mergeRecipes(recipes, left, mid, right, sortByRating);
}

// These functions match the calls in the group's main.cpp.
inline void mergeSortByTime(std::vector<Recipe>& recipes,
                            int left, int right) {
    mergeSort(recipes, left, right, false);
}

inline void mergeSortByRating(std::vector<Recipe>& recipes,
                              int left, int right) {
    mergeSort(recipes, left, right, true);
}

#endif
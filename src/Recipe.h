#ifndef RECIPE_H
#define RECIPE_H

#include <string>
#include <vector>


struct Recipe {
    int id;
    std::string name;
    int cookingTime;   // minutes
    double rating;     // 1.0 - 5.0
    std::vector<std::string> ingredients;
};

#endif

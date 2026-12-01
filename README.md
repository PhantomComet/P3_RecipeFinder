# Recipe Finder and Sorting System — COP3530 Project 3 (Group 12)

**Team:** Isabel Espinoza ([@PhantomComet](https://github.com/PhantomComet)), Logan Brahs, Sean Doran

Recipe Finder loads 100,000 recipes from the Food.com dataset and lets you search them by name or by ingredient. You can then sort the results by cook time or rating using either **3-way Quick Sort** or **Merge Sort**. The program times each sort, so the two algorithms can be compared on the same data.

## Features
- Search recipes by name (case-insensitive, partial match)
- Search by one or more ingredients, comma separated (a recipe must contain all of them)
- Sort results by cook time (fastest first) or rating (highest first)
- Choose Quick Sort or Merge Sort for each sort, with the run time shown in ms
- Compare both algorithms on identical copies of the full 100k dataset
- Page through results 10 at a time

## Getting the dataset
The dataset is too large for GitHub, so download it yourself:

1. Download **recipes.csv** from Kaggle: <https://www.kaggle.com/datasets/irkaal/foodcom-recipes-and-reviews>
2. Make a `data` folder in the root of this repository and put `recipes.csv` inside it:
   ```
   P3_RecipeFinder/
   ├── data/
   │   └── recipes.csv
   └── src/
   ```

On the full Kaggle file the program reads about 136,000 rows to collect the first 100,000 recipes that have a name, a time, and a rating. Rows missing any of these are skipped, so every loaded recipe can be sorted both ways. Cook time comes from the `TotalTime` column, falling back to `CookTime` when `TotalTime` is empty.

## Building
You need a C++17 compiler (g++, clang++, or MSVC). From the repository root:

```bash
g++ -std=c++17 -O2 -o recipefinder src/main.cpp
```

In CLion or VS Code, just build `src/main.cpp`. The headers in `src/` are included automatically.

## Running
From the repository root:

```bash
./recipefinder                       # uses data/recipes.csv
./recipefinder path/to/recipes.csv   # or give the path yourself
```

On Windows run `recipefinder.exe`. If the file isn't found, the program asks you for its path.

### Example session
```
========== RECIPE FINDER ==========
1. Search recipes by name
2. Search recipes by ingredient(s)
3. Browse all recipes
4. Compare Quick Sort vs Merge Sort
5. Exit
Enter your choice: 2
Ingredients (comma separated, e.g. chicken, garlic): chicken, garlic

5793 recipe(s) found.

Sort by:
  1. Cook time (fastest first)
  2. Rating (highest first)
Choice: 1

Algorithm:
  1. Quick Sort
  2. Merge Sort
Choice: 2

Merge Sort sorted 5793 recipes in 22.1 ms
```

## Project structure
| File | Contents |
|---|---|
| `src/main.cpp` | Quick Sort, Merge Sort, search, and the menu |
| `src/Recipe.h` | The `Recipe` struct (id, name, cook time, rating, ingredients) |
| `tests/test_loader.cpp` | Checks for the CSV loader (run: `g++ -std=c++17 -o test_loader tests/test_loader.cpp && ./test_loader`) |
| `src/RecipeLoader.h` | CSV reader for the Kaggle file (handles quoted fields, embedded commas and newlines, ISO-8601 durations like `PT1H30M`, and `c("...")` ingredient lists) |

## Complexity (n = number of recipes, k = number of query ingredients, m = ingredients per recipe)
| Operation | Worst case |
|---|---|
| Load dataset | O(n · L), where L is the average row length |
| Search by name | O(n · s), where s is the name length |
| Search by ingredients | O(n · k · m) |
| 3-way Quick Sort | O(n²) worst, O(n log n) expected (middle pivot, duplicates grouped) |
| Merge Sort | O(n log n) |

/*
 * ============================================================
 * DATA.H - Data Structures and Database
 * Smart Food Inspector - DAA Project
 * ============================================================
 */
#ifndef DATA_H
#define DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

#define MAX_PRODUCTS 40
#define MAX_INGREDIENTS 70
#define MAX_NAME 100
#define MAX_ALT 200
#define MAX_INGR_LIST 350
#define MAX_GRAPH_NODES 120
#define INF 999999

/* ============================================================
 * STRUCTURES
 * ============================================================ */

typedef struct {
    char name[MAX_NAME];
    char type[15];          /* "Safe" or "Harmful" */
    char alternatives[MAX_ALT];
    int calories;           /* per serving */
    int healthScore;        /* 1-10 (10 = best) */
    int riskScore;          /* 0-10 (10 = most risky) */
} Ingredient;

typedef struct {
    char name[MAX_NAME];
    char ingredients[MAX_INGR_LIST];
    char type[15];
    int calories;
    int healthScore;
    int riskScore;
} Product;

/* ============================================================
 * INGREDIENT DATABASE (with calories, healthScore, riskScore)
 * ============================================================ */

Ingredient ingredients[] = {
    /* Harmful Ingredients */
    {"Monosodium Glutamate",   "Harmful", "MSG, E621",                                       5,  2, 7},
    {"Artificial Color",       "Harmful", "E102, Tartrazine",                                 0,  1, 8},
    {"Preservative",           "Harmful", "E210, Benzoic Acid",                               0,  1, 7},
    {"Palm Oil",               "Harmful", "Vegetable Oil, Vegetable Fat",                   120,  2, 8},
    {"Refined Flour",          "Harmful", "White Flour, Maida, Plain Flour",                100,  2, 6},
    {"Homosalate",             "Harmful", "Homomenthyl Salicylate, Filtersol A",              0,  1, 9},
    {"Petrolatum",             "Harmful", "Petroleum Jelly, Vaseline",                        0,  1, 9},
    {"Coumarin",               "Harmful", "2H-1-Benzopyran-2-one",                            0,  1, 8},
    {"Artificial Sweeteners",  "Harmful", "Saccharin, Sucralose, Aspartame",                  0,  2, 7},
    {"High-Fructose Corn Syrup","Harmful","Corn Syrup, Maize Syrup",                         70,  1, 9},
    {"Trans Fats",             "Harmful", "Partially Hydrogenated Oils",                    130,  1, 10},
    {"Artificial Flavors",     "Harmful", "Synthetic Dyes, FD&C Colors",                      0,  1, 8},
    {"Sodium Nitrite",         "Harmful", "Nitrites, E250, E251",                             0,  1, 8},
    {"BHA",                    "Harmful", "E320, Butyl Hydroxyanisole",                       0,  1, 7},
    {"BHT",                    "Harmful", "E321, Butyl Hydroxytoluene",                       0,  1, 7},
    {"Carrageenan",            "Harmful", "Irish Moss Extract, E407",                         5,  2, 6},
    {"Sulfites",               "Harmful", "Sulfur Dioxide, E220",                             0,  2, 7},
    {"Brominated Vegetable Oil","Harmful","BVO, Brominated Soybean Oil",                      0,  1, 9},
    {"Potassium Bromate",      "Harmful", "Bromated Flour",                                   0,  1, 9},
    {"Azodicarbonamide",       "Harmful", "ADA, E927",                                        0,  1, 8},
    {"Olestra",                "Harmful", "Sucrose Polyester",                                0,  1, 7},
    {"Red 40",                 "Harmful", "Allura Red AC, E129",                              0,  1, 8},
    {"Yellow 5",               "Harmful", "Tartrazine, E102",                                 0,  1, 8},
    {"Glyphosate",             "Harmful", "Herbicide Residue",                                0,  1, 10},
    {"Pesticides",             "Harmful", "Agricultural Residues",                            0,  1, 10},
    {"Heavy Metals",           "Harmful", "Lead, Cadmium, Mercury",                           0,  1, 10},
    {"Antibiotics",            "Harmful", "Residual Antibiotics",                             0,  1, 9},
    {"Saturated Fat",          "Harmful", "Animal Fat, Butter Fat",                         130,  2, 7},
    {"Propylparaben",          "Harmful", "E216",                                             0,  1, 8},
    {"Methylparaben",          "Harmful", "E218",                                             0,  1, 8},
    {"Polysorbate 80",         "Harmful", "Tween 80, E433",                                   0,  1, 7},
    {"Titanium Dioxide",       "Harmful", "TiO2, E171",                                       0,  1, 8},
    {"Caramel Color",          "Harmful", "E150a-d",                                         10,  2, 6},
    {"Xanthan Gum",            "Harmful", "E415",                                             5,  3, 4},
    {"Guar Gum",               "Harmful", "E412",                                             5,  3, 4},
    {"Maltodextrin",           "Harmful", "Modified Corn Starch",                             95,  2, 5},
    {"Sucrose Esters",         "Harmful", "E473",                                              0,  2, 5},
    {"Cochineal Extract",      "Harmful", "Carmine, Natural Red 4",                            0,  2, 6},
    {"Diacetyl",               "Harmful", "Artificial Butter Flavor",                          0,  1, 8},
    {"Hydrogenated Oils",      "Harmful", "Hydrogenated Vegetable Oils",                    130,  1, 9},
    {"Propylene Glycol",       "Harmful", "E1520",                                             0,  1, 7},
    {"Sodium Benzoate",        "Harmful", "Benzoate of Soda, E211",                            0,  1, 7},
    {"Stabilizers",            "Harmful", "E410, E412, E407",                                  0,  2, 5},
    {"Emulsifier",             "Harmful", "Lecithin E322, Mono Diglycerides",                  0,  2, 5},
    /* Safe Ingredients */
    {"Salt",                   "Safe",    "Table Salt, NaCl",                                  0,  5, 2},
    {"Sugar",                  "Safe",    "Sucrose, Cane Sugar",                              50,  3, 3},
    {"Iodized Salt",           "Safe",    "Sodium Chloride, Table Salt",                       0,  6, 1},
    {"Vegetables",             "Safe",    "Veggies",                                          25,  9, 0},
    {"Peanuts",                "Safe",    "Groundnuts, Arachis Hypogaea",                    170,  7, 1},
    {"Semolina",               "Safe",    "Suji",                                            150,  6, 1},
    {"Vitamin E",              "Safe",    "Tocopherol",                                        0,  9, 0},
    {"Vitamin C",              "Safe",    "Ascorbic Acid",                                     0, 10, 0},
    {"Vinegar",                "Safe",    "Acetic Acid",                                       3,  6, 0},
    {"Potatoes",               "Safe",    "Aloo",                                            110,  7, 0},
    {"Milk",                   "Safe",    "Dairy Milk",                                       80,  8, 0},
    {"Water",                  "Safe",    "H2O",                                               0, 10, 0},
    {"Tamarind",               "Safe",    "Imli",                                             30,  6, 0},
    {"Rice Flour",             "Safe",    "Ground Rice",                                     130,  6, 1},
    {"Wheat Flour",            "Safe",    "Atta, Whole Wheat",                               120,  7, 1},
    {"Turmeric",               "Safe",    "Haldi",                                            15,  9, 0},
    {"Cumin",                  "Safe",    "Jeera",                                            20,  8, 0},
    {"Olive Oil",              "Safe",    "Extra Virgin Olive Oil",                          120,  8, 1},
    {"Lemon",                  "Safe",    "Nimbu",                                            15,  8, 0},
    {"Garlic",                 "Safe",    "Lehsun",                                           10,  9, 0},
    {"Ginger",                 "Safe",    "Adrak",                                             5,  9, 0}
};

int numIngredients = sizeof(ingredients) / sizeof(ingredients[0]);

/* ============================================================
 * PRODUCT DATABASE (with calories, healthScore, riskScore)
 * ============================================================ */

Product products[] = {
    {"Noodles",         "Salt, Sugar, Artificial Color, Preservative",                          "Harmful", 350, 3, 7},
    {"Instant Noodles", "Monosodium Glutamate, Salt, Artificial Color",                        "Harmful", 400, 2, 8},
    {"Canned Soup",     "Preservative, Salt",                                                  "Harmful", 180, 3, 7},
    {"Pizza",           "Refined Flour, Salt, Vegetables, Preservative",                       "Harmful", 550, 3, 7},
    {"Salad",           "Vegetables, Olive Oil, Vinegar, Lemon",                               "Safe",    120, 9, 0},
    {"Gluten-Free Bread","Rice Flour, Salt, Water",                                            "Safe",    180, 6, 1},
    {"Gulab Jamun",     "Milk, Refined Flour, Sugar",                                          "Harmful", 380, 3, 6},
    {"Pani Puri",       "Semolina, Refined Flour, Tamarind, Potatoes",                         "Harmful", 200, 4, 5},
    {"Chips",           "Potatoes, Salt, Artificial Flavors, Palm Oil",                        "Harmful", 530, 2, 8},
    {"Kulfi",           "Milk, Sugar, Water",                                                  "Safe",    200, 6, 1},
    {"Ice Cream",       "Milk, Sugar, Artificial Color, Stabilizers",                          "Harmful", 250, 3, 6},
    {"Energy Drinks",   "Sugar, Artificial Sweeteners, Artificial Color",                      "Harmful", 110, 1, 9},
    {"Pasta",           "Semolina, Preservative, Artificial Color, Sugar",                     "Harmful", 370, 3, 7},
    {"Nuggets",         "Wheat Flour, Salt, Preservative, Artificial Flavors",                 "Harmful", 300, 3, 7},
    {"Paratha",         "Wheat Flour, Salt, Water, Palm Oil",                                  "Harmful", 320, 4, 5},
    {"Coca Cola",       "Sugar, Caramel Color, Water",                                         "Harmful", 140, 2, 7},
    {"Pepsi",           "Sugar, Caramel Color, Water",                                         "Harmful", 150, 2, 7},
    {"Maza",            "Water, Sugar, Preservative, Artificial Color",                        "Harmful", 120, 2, 7},
    {"Frooti",          "Water, Sugar, Preservative, Artificial Color",                        "Harmful", 110, 2, 7},
    {"Chocolate",       "Sugar, Milk, Saturated Fat, Heavy Metals",                            "Harmful", 540, 3, 8},
    {"Kurkure",         "Rice Flour, Salt, Palm Oil, Artificial Flavors",                      "Harmful", 500, 2, 8},
    {"Idli Batter",     "Rice Flour, Salt, Water",                                             "Safe",    150, 7, 1},
    {"Fruit Juice",     "Water, Sugar, Vitamin C, Preservative",                               "Harmful", 130, 4, 5},
    {"Green Tea",       "Water, Lemon, Ginger",                                                "Safe",     5, 10, 0},
    {"Dal Rice",        "Rice Flour, Turmeric, Salt, Cumin, Garlic",                           "Safe",    300, 8, 1},
    {"Poha",            "Rice Flour, Turmeric, Potatoes, Peanuts, Lemon",                      "Safe",    250, 8, 0},
    {"Upma",            "Semolina, Vegetables, Salt, Cumin, Ginger",                           "Safe",    220, 8, 0},
    {"Maggi",           "Refined Flour, Monosodium Glutamate, Palm Oil, Salt",                 "Harmful", 420, 2, 9}
};

int numProducts = sizeof(products) / sizeof(products[0]);

/* ============================================================
 * GLOBAL VARIABLES
 * ============================================================ */

int graph[MAX_GRAPH_NODES][MAX_GRAPH_NODES];
int numGraphNodes = 0;

/* ============================================================
 * UTILITY FUNCTIONS
 * ============================================================ */

/* Case-insensitive string comparison (portable) */
int myStricmp(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* Convert string to lowercase */
void toLowerStr(const char *src, char *dest) {
    int i = 0;
    while (src[i]) {
        dest[i] = tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

/* Print a decorative line */
void printLine(int len) {
    for (int i = 0; i < len; i++) printf("=");
    printf("\n");
}

/* Print a section header */
void printHeader(const char *title) {
    printf("\n");
    printLine(60);
    printf("  %s\n", title);
    printLine(60);
}

/* Swap two strings */
void swapStr(char a[MAX_NAME], char b[MAX_NAME]) {
    char temp[MAX_NAME];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

#endif /* DATA_H */

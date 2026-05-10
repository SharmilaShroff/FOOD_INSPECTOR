#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

#define MAX_PRODUCTS 40
#define MAX_INGREDIENTS 70
#define MAX_NAME 100
#define MAX_GRAPH_NODES 120

// Structures for product and ingredient data
typedef struct {
    char name[50];
    char type[10];
    char alternatives[120];
    int calories;
    int healthScore;
    int riskScore;
} Ingredient;

typedef struct {
    char name[50];
    char ingredients[200];
    char type[10];
    int calories;
    int healthScore;
    int riskScore;
} Product;

// List of predefined ingredients
Ingredient ingredients[] = {
    {"Monosodium Glutamate", "Harmful", "MSG, E621"},
    {"Salt", "Safe", "Table Salt, NaCl"},
    {"Sugar", "Safe", "Sucrose,Cane Sugar, High-Fructose Corn Syrup(HFCS)"},
    {"Artificial Color", "Harmful", "E102, Tartrazine"},
    {"Preservative", "Harmful", "E210, Benzoic Acid"},
    {"Palm Oil","Harmful","Vegetable Oil, Vegetable Fat"},
    {"Refined Flour","Harmful","White Flour, Maida, Plain Flour"},
    {"Iodized Salt","Safe", "Sodium Chlroide, Table Salt"},
    {"Vegetables","Safe","Veggies"},
    {"Homosalate","Harmful","Homomenphyn Salicylate, Filtersol A, Heliopan"},
    {"Petrolatum","Harmful","Petroleum Jelly, White/Yellow Petrolatum, Vaseline"},
    {"Coumarin","Harmful","2H-1-Benzopyran-2-one"},
    {"Artificial Sweeteners","Harmful","Saccharin, Sucralose, Aspartame"},
    {"High-Fructose corn Syrup","Harmful","Corn Syrup, Maize Syrup, Glucose Fructose Syrup"},
    {"Trans Fats","Harmful","Partially Hydrogenated Oils, Fully Hydrogenated Oils"},
    {"Artificial Colors and Flavors","Harmful","Synthetic Dyes, Artificial Flavoring Agents, FD&C Colors(e.g., Red 40, Yellow 5)"},
    {"Sodium Nitrite and Nitrate","Harmful","Nitrites, Nitrates, E250, E251"},
    {"Monosodium Glutamate(MSG)","Harmful","Glutamic Acid, Hydrolyzed Vegetable Protein, Autolyzed Yeast Extract, E621"},
    {"Butylated Hydroxyanisole(BHA)","Harmful","E320, Butyl Hydroxyanisole"},
    {"Butylated Hydroxytoluene(BHT)","Harmful","E321, Butyl Hydroxytoluene"},
    {"Carrageenan","Harmful","Irish Moss Extract, E407"},
    {"Sulfites","Sulfur Dioxide, Potassium Bisulfite, Sodium Bisulfite, E220 to E228"},
    {"Brominated Vegetable Oil(BVO)", "Harmful","Brominated Soybean Oil, Brominated Corn Oil"},
    {"Potassium Bromate","Harmful","Bromated Flour"},
    {"Azodicarbonamide","Harmful","ADA, E927"},
    {"Olestra", "Harmful", "Sucrose Polyester"},
    {"Red 40","Harmful","Allura Red AC, E129"},
    {"Yellow 5","Harmful","Tartrazine, E102"},
    {"Glyphosate","Harmful","Herbicide Residue"},
    {"Pesticides","Harmful","Agricultural Residues"},
    {"Heavy Metals","Harmful","Lead, Cadmium Mercury"},
    {"Antibiotics","Harmful","Residual Antibiotics(from livestock farming)"},
    {"Saturated fat","Harmful","Animal Fat, Butter Fat, Palm Oil"},
    {"Propylparaben","Harmful","Propyl p-Hydroxybenzoate, E216"},
    {"Methylparaben","Harmful","Methyl p-Hydroxybenzoate, E218"},
    {"Polysorbate 80","Harmful","Tween 80, E433"},
    {"Titanium Dioxide","Harmful","TiO2, E171"},
    {"Caramel Color","Harmful","E150a-d"},
    {"Xanthan Gum","Harmful","E415"},
    {"Guar Gum","Harmful","E412"},
    {"Maltodextrin","Harmful","Modified Corn Starch, Glucose Polymer, Hydrolyzed Starch, Vegetable Starch Hydrolysate"},
    {"Sucrose Esters","Harmful", "Sucrose Fatty Acid Esters, E473"},
    {"Azodicarbonamide","Harmful","ADA, E927"},
    {"Cochineal Extract","Harmful","Carmine, Natural Red 4"},
    {"Diacetyl","Harmful","Artificial Butter Flavor"},
    {"Hydrogenated Oils","Harmful","Hydrogenated Vegetable Oils"},
    {"Polysorbate 80","Harmful","Tween 80, Polyoxyethylene Sorbitan, Monooleate, E433"},
    {"Propylene Glycol","Harmful","E1520"},
    {"Sodium Benzoate","Harmful","Benzoate of Soda, E211"},
    {"Peanuts","Safe","Groundnuts, Arachis Hypogaea"},
    {"Stabilizers","Harmful","E410, E412, E407"},
    {"Emulsifier","Harmful","Lecithin(E322), Mono and Diglycerides"},
    {"Semolina","Safe","Suji"},
    {"Vitamin E","Safe","Tocopherol"},
    {"Vitamin C","Safe","Ascorbic Acid"},
    {"Vinegar","Safe","Acetic Acid"},
    {"Potatoes","safe"},
    {"milk","safe"},
    {"water","safe"},
    {"tamarind","safe"}
};

// List of predefined products with associated ingredients
Product products[] = {
    {"Noodles", "Salt, Sugar, Artificial Color, Preservative", "Safe"},
    {"Instant Noodles", "Monosodium Glutamate, Salt, Artificial Color", "Harmful"},
    {"Canned Soup", "Preservative, Salt", "Harmful"},
    {"Pizza","Cheese, tomato, flour, pepporoni, maida","Harmful"},
    {"Salad","Lettuce, tomato, cucumber, olive oil","Safe"},
    {"Gluten-free bread","rice flour, tapioca, starch, salt","Safe"},
    {"Gulab Jamun","milk solids, refined flour, sugar syrup","Safe"},
    {"Pani puri","semolina,White flour, tamarind water, Potatoes","Safe"},
    {"Chips","Potatoes, salt, artificial flavoring, oil","Safe"},
    {"Kulfi","milk, sugar, elaichi, cream","Safe"}, 
    {"Ice Cream"," milk, sugar, artificial colours, stabilizer","Safe"},
    {"Energy Drinks"," caffeine, sugar, aspartame, artificial colours","Safe"},
    {"Pasta", "Durum wheat semolina, preservatives, artificial colours, artificial flavors, added sugar, high fat content","Safe"},
    {"Puliogrey"," Preservatives, Artificial Flavors, flavor Enhancers, Artificial Colors, Anti-Caking Agents, Rice, flour, tamarind powder, red chilli powder, Turmeric powder, curry leaves, Mustard Seeds Powder, Cumin Seeds Powder, Asafoetida Powder, Salt, Dry Ginger Powder, Garlic Powder","Safe"},
    {"Chitranna", " Artificial colors, Artificial Flavors, MSG, Preservatives, Rice Flour, Lemon Powder, Salt, Red Chilli Powder, Turmeric Powder, Mustard Seeds Powder, Cumin Seeds Powder, Curry Leaves Powder, Asafoetida Powder","Safe"},
    {"Nuggets","Chicken, Breadcrumbs, Flour, Eggs, Seasonings, Bindings, Flavorings, Preservatives","Harmful"},
    {"Parata","Raising Agents, Preservatives, Flavor, Enhancers, Wheat Flour, Oil, Salt, Water","Safe"},
    {"Coco cola","Carbonated Water, Sugar, Caramel Color, Phosphoric Acid, Natural Flavors, Caffeine","Harmful"},
    {"Pepsi","Carbonated Water, Sugar, Caramel Color, Phosphoric Acid, Caffeine, Citric Acid, Natural Flavors","Harmful"},
    {"Maza","Water, Mango Pulp, Sugar, Acidity Regulators, Preservatives, Flavors, Colors","Harmful"},
    {"Frooti","Water, Mango Pulp, Sugar, Acidity Regulators(Citric Acid), Antioxidant(Ascorbic Acid), Preservative(Potassium Sorbate),Artificial Mango Flavoring, Coloring Agent","Harmful"},
    {"7UP","Carbonated Water, Sugar, Citric Acid, Natural Flavors, Malic Acid, Acidity Regulators(Sodium Citrate), Sweetener(Steviol Glycosides)","Harmful"},
    {"Fanta","Carbonated Water, Sugar, Citric Acid, Natural Flavors, Preservatives, Colors","Harmful"},
    {"Mirinda","Carbonated Water, Sugar, Citric Acid, Natural Flavors, Preservatives, Colors","Harmful"},
    {"Chocolate","Cocoa Mass, Sugar, Cocoa Butter, Milk Solids, Milk Fat, Lecithin, Vanilla, Sugar, Milk Solids, Milk Fat, Heavy Metals","Safe"},
    {"Kurkure","Rice Meal, Edible Vegetable Oil, Corn Meal, Gram Meal, Spices, Salt, Sugar, Vegetable Oil","Harmful"},
    {"Idli, Vada Batter","Rice Flour, Urad Dal Flour, Raising Agents, Flavor Enhancers, Preservatives, Salt, Water","Safe"}
};
// Function to classify ingredients as safe or harmful
void classifyIngredients(char *ingredientList) {
    char ingredientCopy[200];
    strcpy(ingredientCopy, ingredientList); // Copy ingredient list to modify it
    char *token = strtok(ingredientCopy, ", "); // Split by comma and space

    printf("Safe Ingredients:\n");
    int safeCount = 0, harmfulCount = 0;

    // Temporary storage for harmful ingredients
    char harmfulIngredients[200] = "";

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < sizeof(ingredients) / sizeof(ingredients[0]); i++) {
            if (strcasecmp(token, ingredients[i].name) == 0) {
                found = 1;
                if (strcasecmp(ingredients[i].type, "Safe") == 0) {
                    printf("  - %s\n", ingredients[i].name);
                    safeCount++;
                } else if (strcasecmp(ingredients[i].type, "Harmful") == 0) {
                    strcat(harmfulIngredients, token);
                    strcat(harmfulIngredients, "\n");
                    harmfulCount++;
                }
                break;
            }
        }
        if (!found) {
            strcat(harmfulIngredients, token);
            strcat(harmfulIngredients, "\n");
            harmfulCount++;
        }
        token = strtok(NULL, ", ");
    }

    if (safeCount == 0) {
        printf("  None\n");
    }

    printf("\nHarmful Ingredients:\n");
    if (harmfulCount == 0) {
        printf("  None\n");
    } else {
        printf("%s", harmfulIngredients);
    }
}

// Function to check a product and list its ingredients
void checkProduct(char *input) {
    int found = 0;
    for (int i = 0; i < sizeof(products) / sizeof(products[0]); i++) {
        if (strcasecmp(products[i].name, input) == 0) {
            printf("Product: %s is %s.\n", products[i].name, products[i].type);
            printf("Ingredients:\n%s\n\n", products[i].ingredients);
            classifyIngredients(products[i].ingredients);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Product: %s is not listed.\n", input);
    }
}

// Function to check an ingredient
void checkIngredient(char *input) {
    int found = 0;
    for (int i = 0; i < sizeof(ingredients) / sizeof(ingredients[0]); i++) {
        // Check if the input matches the main name
        if (strcasecmp(ingredients[i].name, input) == 0) {
            printf("Ingredient: %s is %s.\n", ingredients[i].name, ingredients[i].type);
            printf("Alternative Names: %s\n", ingredients[i].alternatives);
            found = 1;
            break;
        }
        // Check if the input matches any alternative name
        char altNames[100];
        strcpy(altNames, ingredients[i].alternatives); // Copy alternatives to a temporary string
        char *token = strtok(altNames, ", ");          // Split the alternatives by commas
        while (token != NULL) {
            if (strcasecmp(token, input) == 0) {
                printf("Ingredient: %s is %s.\n", ingredients[i].name, ingredients[i].type);
                printf("Alternative Names: %s\n", ingredients[i].alternatives);
                found = 1;
                break;
            }
            token = strtok(NULL, ", "); // Move to the next alternative name
        }
        if (found) break;
    }
    if (!found) {
        printf("Ingredient: %s is not listed.\n", input);
    }
}

int main() {
    char choice;
    char input[50];

    printf("Welcome to the Product and Ingredient Checker!\n");
    printf("Do you want to check a Product (P) or an Ingredient (I)? Enter P or I: ");
    scanf(" %c", &choice);

    if (choice == 'P' || choice == 'p') {
        printf("Enter the product name: ");
        scanf(" %[^\n]%*c", input);
        checkProduct(input);
    } else if (choice == 'I' || choice == 'i') {
        printf("Enter the ingredient name: ");
        scanf(" %[^\n]%*c", input);
        checkIngredient(input);
    } else {
        printf("Invalid choice. Please restart the program.\n");
    }

    return 0;
} 
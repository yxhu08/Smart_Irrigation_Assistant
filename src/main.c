

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------------------- MACROS -------------------------- */
#define MAX_CROPS 5
#define MAX_NAME 30

#define SAVE_FILE "irrigation_log.txt"

#define CLEAR_SCREEN system("cls")  // For Windows
#define LINE printf("--------------------------------------------------\n")

/* Weather conditions */
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2

/* ---------------------- STRUCTURES ----------------------- */
typedef struct {
    char name[MAX_NAME];
    char season[MAX_NAME];
    int total_water;   // liters for whole crop cycle
    int days;          // number of days crop grows
} Crop;

typedef struct {
    char soil_name[MAX_NAME];
    char region[MAX_NAME];
} SoilInfo;

typedef struct {
    Crop *crop;
    SoilInfo soil;
    int daily_water;
} IrrigationPlan;

/* ------------------ FUNCTION DECLARATIONS ---------------- */
void loadCrops(Crop crops[]);
void weatherMessage(int weather);
int generateWeather();
void saveToFile(IrrigationPlan *plan);
void calculatePlan(IrrigationPlan *plan);

/* ========================================================= */
/* ------------------------- MAIN --------------------------- */
/* ========================================================= */

int main() {
    Crop crops[MAX_CROPS];
    loadCrops(crops);

    IrrigationPlan plan;
    char userCrop[MAX_NAME];

    printf("\nSMART IRRIGATION ASSISTANT\n");
    LINE;

    printf("Enter crop name: ");
    scanf("%s", userCrop);

    /* Search crop */
    int found = -1;
    for (int i = 0; i < MAX_CROPS; i++) {
        if (strcmp(crops[i].name, userCrop) == 0) {
            found = i;
            plan.crop = &crops[i];
            break;
        }
    }

    if (found == -1) {
        printf("? Crop not found in database!\n");
        return 0;
    }

    printf("Enter soil type (e.g., Loamy, Sandy): ");
    scanf("%s", plan.soil.soil_name);

    printf("Enter region (e.g., North, South): ");
    scanf("%s", plan.soil.region);

    calculatePlan(&plan);

    LINE;
    printf("\n?? Crop: %s\n", plan.crop->name);
    printf("?? Recommended Season: %s\n", plan.crop->season);
    printf("?? Total Water Needed: %d L\n", plan.crop->total_water);
    printf("?? Daily Water Needed: %d L/day\n\n", plan.daily_water);

    saveToFile(&plan);

    printf("Weather simulation for 7 days:\n");
    LINE;

    srand(time(0));
    for (int day = 1; day <= 7; day++) {
        int w = generateWeather();
        printf("Day %d: ", day);
        weatherMessage(w);

        /* Reduce water if rainy */
        if (w == RAINY)
            printf("?? Reduce watering by 50%%\n");
        else if (w == CLOUDY)
            printf("?? Reduce watering by 20%%\n");
        else
            printf("?? Give full daily water: %d L\n", plan.daily_water);

        LINE;
    }

    return 0;
}

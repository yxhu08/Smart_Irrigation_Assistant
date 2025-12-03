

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

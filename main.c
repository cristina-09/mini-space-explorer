#include <stdio.h>
#include <stdlib.h>
#include <time.h>


// Constants for hazards
#define HAZARD_CHANCE 25         // 25% chance to encounter a hazard
#define SPEED_PENALTY 0.6        // If hazard occurs, speed is reduced to 60%
#define FUEL_PENALTY 1.3         // If hazard occurs, fuel consumption increases to 130%

/**
 * Simulates one leg of the journey.
 *
 * Parameters:
 *   - distance: how far the spaceship must travel (km)
 *   - baseSpeed: spaceship's base speed (km/s)
 *   - baseFuelRate: base fuel consumption (liters/km)
 *   - currentFuel: pointer to the spaceship's remaining fuel (liters)
 *
 * Returns:
 *   - The travel time (in seconds) for this leg.
 *
 * Side Effects:
 *   - May reduce currentFuel (if there's enough fuel).
 *   - If there's not enough fuel, it sets currentFuel to zero (ship runs out of fuel).
 */
double exploring_space(double distance, double baseSpeed, double baseFuelRate, double *currentFuel) {
    double speed = baseSpeed;
    double fuelRate = baseFuelRate;

    // Random hazard check (1 to 100)
    int hazardRoll = rand() % 100 + 1;
    if (hazardRoll <= HAZARD_CHANCE) {
        printf(" A hazard occurred! Speed reduced and fuel consumption increased!\n");
        speed     *= SPEED_PENALTY;
        fuelRate  *= FUEL_PENALTY;
    }

    // Calculate time and fuel usage for this leg
    double Time  = distance / speed;     // in seconds
    double fuelUsed = distance * fuelRate;  // in liters

    // Check if the spaceship has enough fuel
    if (*currentFuel < fuelUsed) {
        // Not enough fuel; the journey ends here
        *currentFuel = 0;
    } else {
        // Deduct the fuel for this leg
        *currentFuel -= fuelUsed;
    }

    return Time;
}

int main() {
    time_t currentTime = time(NULL); // Get the current time in seconds.
    int seedValue = (int) currentTime;// Convert the time to an integer.
    srand(seedValue);// Seed the random number generator with the current time.

    int numPlanets;
    double baseSpeed, baseFuelRate, initialFuel;

    //  user inputs
    printf("Welcome to the Mini Space Explorer!\n");
    printf("How many planets do you want to visit? ");
    scanf("%d", &numPlanets);

    printf("Enter your spaceship's base speed (km/s): ");
    scanf("%lf", &baseSpeed);

    printf("Enter your spaceship's base fuel consumption (liters/km): ");
    scanf("%lf", &baseFuelRate);

    printf("Enter your initial amount of fuel (liters): ");
    scanf("%lf", &initialFuel);

    double currentFuel = initialFuel;
    double totalTravelTime = 0.0;

    // Simulate travel to each planet
    for (int i = 0; i < numPlanets; i++) {
        printf("\n Traveling to Planet %d \n", i + 1);

        // Instead of random, user provides distance
        double distance;
        printf("Enter the distance from Planet %d to Planet %d (in km): ", i, i + 1);
        scanf("%lf", &distance);

        // Simulate this leg
        double Time = exploring_space(distance, baseSpeed, baseFuelRate, &currentFuel);
        totalTravelTime += Time;

        // Display results for this leg
        printf("Travel time for this portion of space: %.2f seconds (%.2f hours)\n",
               Time, Time / 3600.0);
        printf("Remaining fuel: %.2f liters\n", currentFuel);

        // Check if we ran out of fuel mid-journey
        if (currentFuel <= 0) {
            printf("\n You have run out of fuel mid-journey!\n");
            break;
        }
    }

    // Final summary
    if (currentFuel <= 0) {
        // Could not reach all planets
        printf("\nMission failed! You did NOT reach all %d planets.\n", numPlanets);
    } else {
        // Successfully reached all planets
        printf("\nCongratulations! You visited all %d planets successfully.\n", numPlanets);
        printf("Total travel time: %.2f seconds (%.2f hours)\n",
               totalTravelTime, totalTravelTime / 3600.0);
        printf("Final remaining fuel: %.2f liters\n", currentFuel);
    }

    return 0;}

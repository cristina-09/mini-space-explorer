# Mini Space Explorer

A console-based space travel simulator written in C. The user plans a journey across several planets, and the program calculates the travel time and fuel consumption for each leg of the trip, with random hazards that can slow the spaceship down and increase fuel usage.

## Features

- **User-defined mission:** number of planets, base speed, base fuel consumption, initial fuel and the distance between consecutive planets.
- **Per-leg simulation:** travel time and fuel usage are calculated separately for each segment of the journey.
- **Random hazards:** each leg has a 25% chance of a hazard, which reduces the speed to 60% and increases fuel consumption to 130%.
- **Fuel management:** if the spaceship runs out of fuel mid-journey, the mission fails.
- **Mission summary:** total travel time (in seconds and hours) and remaining fuel at the end of a successful mission.

## How it works

For each leg of the journey, the `exploring_space()` function:

1. Rolls a random number between 1 and 100. If it is 25 or lower, a hazard occurs and the speed and fuel rate penalties are applied.
2. Calculates the travel time and the fuel needed:

   ```
   time      = distance / speed
   fuel used = distance * fuel rate
   ```

3. Subtracts the fuel used from the remaining fuel, or sets it to zero if there is not enough fuel to complete the leg.

The hazard parameters are defined as constants at the top of `main.c`:

- `HAZARD_CHANCE = 25`: chance (%) of a hazard on each leg
- `SPEED_PENALTY = 0.6`: speed multiplier when a hazard occurs
- `FUEL_PENALTY = 1.3`: fuel rate multiplier when a hazard occurs

The random number generator is seeded with the current time, so each run produces different hazards.

## Build and run

Compile with GCC: `gcc main.c -o mini_space_explorer`, then run the program. The project can also be opened in Code::Blocks using `mini_space_explorer.cbp`.

## Example run

```
Welcome to the Mini Space Explorer!
How many planets do you want to visit? 2
Enter your spaceship's base speed (km/s): 500
Enter your spaceship's base fuel consumption (liters/km): 30
Enter your initial amount of fuel (liters): 500000000

 Traveling to Planet 1
Enter the distance from Planet 0 to Planet 1 (in km): 34430
Travel time for this portion of space: 68.86 seconds (0.02 hours)
Remaining fuel: 498967100.00 liters

 Traveling to Planet 2
Enter the distance from Planet 1 to Planet 2 (in km): 24334
Travel time for this portion of space: 48.67 seconds (0.01 hours)
Remaining fuel: 498237080.00 liters

Congratulations! You visited all 2 planets successfully.
Total travel time: 117.53 seconds (0.03 hours)
Final remaining fuel: 498237080.00 liters
```

![Successful mission](docs/run-successful-mission.png)

![Out of fuel](docs/run-out-of-fuel.png)

## References

- B. W. Kernighan, D. M. Ritchie, *The C Programming Language*, Prentice Hall, 1988.
- C reference documentation: https://en.cppreference.com/w/c

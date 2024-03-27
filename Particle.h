#pragma once
#include <random>

struct Particle
{
    int x{0};
    int y{0};

    Particle(int initialX, int initialY) {x = initialX, y = initialY;}

    // Function to perform a single random step
    void move(const int &seed)
    {
        // Generate random direction (up, down, left, right)
        std::mt19937 gen(seed);
        std::uniform_int_distribution<> dis(0, 3);
        int direction = dis(gen);

        // Update position based on direction
        switch (direction)
        {
        case 0:
            y++;
            break;
        case 1:
            y--;
            break;
        case 2:
            x++;
            break;
        case 3:
            x--;
            break;
        }
    }
};
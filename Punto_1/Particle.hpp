#pragma once
#include <random>

struct Particle
{
    int x;
    int y;

    Particle()
    {
        x = 0;
        y = 0;
    }

    // Function to perform a single random step
    void move(std::mt19937 &rdm, const int &step_size)
    {
        // Generate random direction (up, down, left, right)
        std::uniform_int_distribution<> dis(0, 3);
        int direction = dis(rdm);

        // Update position based on direction
        switch (direction)
        {
        case 0:
            y += step_size;
            break;
        case 1:
            y -= step_size;
            break;
        case 2:
            x += step_size;
            break;
        case 3:
            x -= step_size;
            break;
        }
    }
};
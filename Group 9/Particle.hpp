#pragma once
#include <random>

struct Particle
{
    double x;
    double y;

    Particle()
    {
        x = 0.0;
        y = 0.0;
    }

    // Function to perform a single random step
    void move(std::mt19937 &rdm, const double &step_size, const int &boxside)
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

        // Bounce to keep molecule inside
        if (x > boxside / 2) {x -= 2.0 * step_size;}
        if (x < -boxside / 2) {x += 2.0 * step_size;}
        if (y > boxside / 2) {y -= 2.0 * step_size;}
        if (y < -boxside / 2) {y += 2.0 * step_size;}
    }
};
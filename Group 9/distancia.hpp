#pragma once
#include <cmath>
#include <iostream>
#include <vector>
#include "Particle.hpp"

double dist(std::vector<Particle> &parray, const int &nmolecules)
{
    double d = 0.0;
    for (auto &p : parray)
    {
        d += std::pow(p.x, 2.0) + std::pow(p.y, 2.0);
    }
    return std::sqrt(d / nmolecules);
}

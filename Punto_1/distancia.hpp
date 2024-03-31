#pragma once
#include <cmath>
#include <iostream>
#include <vector>
#include "Particle.hpp"

double dist(std::vector<Particle> &parray, const int &nmolecules){
    const int nstates = parray.size();
    double d=0;
    double x;
    for (auto &p : parray){
        d+=std::pow(p.x, 2)+std::pow(p.y, 2);
    }
    return std::sqrt(d/nmolecules);
}

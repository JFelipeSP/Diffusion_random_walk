#pragma once
#include <cmath>
#include <vector>
#include "Particle.hpp"

double probability(int state_index, std::vector<Particle> &parray, const int &nmolecules, const int &boxside, const int &latticesize);

double entropy(std::vector<Particle> &parray, const int &nmolecules, const int &boxside, const int &latticesize);
#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include "Particle.h"

double entropy(const int niterations);

template <class particle_array_t>
double probability(int state_index, particle_array_t &parray, const int &nmolecules, const int &boxside, const int &latticesize);


int main(int argc, char **argv)
{

    std::string finput = argv[1];
    std::ifstream fin(finput);

    std::vector<int> parameters;
    double parameter;
    while (fin >> parameter)
    {
        parameters.push_back(parameter);
    }
    
    const int BOXSIDE = 200;
    const int NMOLECULES = parameters[0];
    const int LATTICESIZE = parameters[1];
    const int NITERATIONS = parameters[2];
    const int SEED = parameters[3];

    for (int ii = 1; ii < 64; ++ii)
    {
        double S = entropy(ii);
        std::cout << ii << "\t" << S << std::endl;
    }
}


template <class particle_array_t>
double probability(int state_index, particle_array_t &parray, const int &nmolecules, const int &boxside, const int &latticesize)
{
    const int ncolumns = boxside / latticesize;
    const int box_area = std::pow(boxside, 2.0);
    const int cell_area = std::pow(latticesize, 2.0);
    const int ncells = box_area / cell_area;
    std::vector<int> histo_counts(ncells, 0);

    //for (int n = 0; n < nmolecules; n++)
    for (auto &p : parray)
    {
        if (p.x >= -boxside/2 && p.x <= boxside/2 && p.y >= -boxside/2 && p.y <= boxside/2)
        {
            int i_index = std::floor((p.x + boxside/2)/latticesize);
            int j_index = std::floor((p.y + boxside/2)/latticesize);
            histo_counts[i_index*ncolumns + j_index]++;
        }
        
    }
    
    return (double)histo_counts[state_index] / (nmolecules);
}


double entropy(const int niteracion)
{

    double probabilidad = 1.0 / niteracion;

    double s = 0.0;

    for (int i = 0; i < niteracion; i++)
    {

        s += probabilidad * std::log(probabilidad);
    }

    return s * (-1);
}
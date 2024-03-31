
#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include "Particle.hpp"
#include "entropy_prob.hpp"


// !The code generates many files that are intended to be analized manually
int main(int argc, char **argv)
{

    std::string finput = argv[1];
    std::ifstream fin(finput);

    std::vector<int> parameters;
    int parameter;
    while (fin >> parameter)
    {
        parameters.push_back(parameter);
    }

    const int STEP_SIZE = 1;
    const int NMOLECULES = parameters[0];
    const int LATTICESIZE = parameters[1];
    const int NITERATIONS = parameters[2];
    const int SEED = parameters[3];
    fin.close();

    std::ofstream fout;
    std::vector<Particle> bodies;
    // const int BOXSIDE = std::atoi(argv[1]);
    for (int BOXSIDE = 100; BOXSIDE <= 340; BOXSIDE += 20)
    {
        const int box_area = std::pow(BOXSIDE, 2);
        const int cell_area = std::pow(LATTICESIZE, 2);
        if (box_area % cell_area != 0)
        {
            std::cerr << "Please insert compatible values for the lattice size";
            return EXIT_FAILURE;
        }

        bodies.resize(NMOLECULES);

        std::string fname = "datos_" + std::to_string(BOXSIDE) + ".txt";
        fout.open(fname);
        std::mt19937 gen(SEED);
        for (int ii = 0; ii <= NITERATIONS; ii += 500)
        {
            for (auto &molecule : bodies)
            {
                molecule.move(gen, STEP_SIZE, BOXSIDE);
            }
            double S = entropy(bodies, NMOLECULES, BOXSIDE, LATTICESIZE);
            fout << ii << "\t" << S << std::endl;
        }
        fout.close();
        bodies.clear();
        
    }
    return EXIT_SUCCESS;
}
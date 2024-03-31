#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include "Particle.hpp"
#include "entropy_prob.hpp"


int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "./punto_1.out input-file.txt" << std::endl;
        return EXIT_FAILURE;
    }
    std::string finput = argv[1];
    std::ifstream fin(finput);

    std::vector<int> parameters;
    int parameter;
    while (fin >> parameter)
    {
        parameters.push_back(parameter);
    }

    const int BOXSIDE = 200;
    const int STEP_SIZE = 1;
    const int NMOLECULES = parameters[0];
    const int LATTICESIZE = parameters[1];
    const int NITERATIONS = parameters[2];
    const int SEED = parameters[3];
    fin.close();

    const int box_area = std::pow(BOXSIDE, 2);
    const int cell_area = std::pow(LATTICESIZE, 2);
    if (box_area % cell_area != 0)
    {
        std::cerr << "Please insert compatible values for the lattice size" << std::endl;
        return EXIT_FAILURE;
    }
    std::vector<Particle> bodies;
    bodies.resize(NMOLECULES);

    std::string foutput = "datos_" + finput;
    std::ofstream fout;
    fout.open(foutput);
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
    return EXIT_SUCCESS;
}

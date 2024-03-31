
#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include "Particle.hpp"
#include "entropy_prob.hpp"
#include "distancia.hpp"


int main(int argc, char **argv)
{

    std::string finput = "input.txt";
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
        std::cerr << "Please insert compatible values for the lattice size";
        return EXIT_FAILURE;
    }

    std::vector<Particle> bodies;
    bodies.resize(NMOLECULES);

    std::ofstream fout;
    std::ofstream fout1;
    fout.open("datos_S1.txt");
    fout1.open("datos_dist.txt");
    std::mt19937 gen(SEED);
    for (int ii = 0; ii <= NITERATIONS; ii ++)
    {
        for (auto &molecule : bodies)
        {
            molecule.move(gen, STEP_SIZE);

            // Bounce to keep molecules inside
            //if (molecule.x > BOXSIDE / 2)
            //{
            //    molecule.x -= 2 * STEP_SIZE;
            //}
            //if (molecule.x < -BOXSIDE / 2)
            //{
            //    molecule.x += 2 * STEP_SIZE;
            //}
            //if (molecule.y > BOXSIDE / 2)
            //{
            //    molecule.y -= 2 * STEP_SIZE;
            //}
            //if (molecule.y < -BOXSIDE / 2)
            //{
            //    molecule.x += 2 * STEP_SIZE;
            //}
        }
        double S = entropy(bodies, NMOLECULES, BOXSIDE, LATTICESIZE);
        double distan = dist(bodies,NMOLECULES);
        fout << ii << "\t" << S << std::endl;
        fout1 << ii << "\t" << distan << std::endl;
    }
    fout.close();
    fout1.close();
    return EXIT_SUCCESS;
}

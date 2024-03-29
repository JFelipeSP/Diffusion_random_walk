
#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include "Particle.hpp"

template <class particle_array_t>
double entropy(particle_array_t &parray, const int &nmolecules, const int &boxside, const int &latticesize);

template <class particle_array_t>
double probability(int state_index, particle_array_t &parray, const int &nmolecules, const int &boxside, const int &latticesize);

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
    fout.open("datos_S1.txt");
    std::mt19937 gen(SEED);
    for (int ii = 0; ii <= NITERATIONS; ii += 500)
    {
        for (auto &molecule : bodies)
        {
            molecule.move(gen, STEP_SIZE);

            //Bounce to keep molecules inside
            if (molecule.x > BOXSIDE/2)
            {
                molecule.x -= STEP_SIZE;
            }
            if (molecule.x < -BOXSIDE/2)
            {
                molecule.x += STEP_SIZE;
            }
            if (molecule.y > BOXSIDE/2)
            {
                molecule.y -= STEP_SIZE;
            }
            if (molecule.y < -BOXSIDE/2)
            {
                molecule.x += STEP_SIZE;
            }
        }
        double S = entropy(bodies, NMOLECULES, BOXSIDE, LATTICESIZE);
        fout << ii << "\t" << S << std::endl;
    }
    fout.close();
    return EXIT_SUCCESS;
}

template <class particle_array_t>
double probability(int state_index, particle_array_t &parray, const int &nmolecules, const int &boxside, const int &latticesize)
{
    const int ncolumns = boxside / latticesize;
    const int box_area = std::pow(boxside, 2);
    const int cell_area = std::pow(latticesize, 2);
    const int ncells = box_area / cell_area; //also number of states
    std::vector<int> histo_counts(ncells, 0);

    for (auto &p : parray)
    {
        //check particle is inside the box
        if (p.x >= -boxside / 2 && p.x <= boxside / 2 && p.y >= -boxside / 2 && p.y <= boxside / 2)
        {
            int i_index = std::floor((p.x + boxside / 2) / latticesize);
            int j_index = std::floor((p.y + boxside / 2) / latticesize);
            //Consider the right border as inside the box
            if (p.x == boxside/2)
            {
                i_index--;
            }
            //Consider the upper border as inside the box
            if (p.y == boxside/2)
            {
                j_index--;
            }
            histo_counts[i_index * ncolumns + j_index]++;
        }
    }

    return (double)histo_counts[state_index] / nmolecules;
}

template <class particle_array_t>
double entropy(particle_array_t &parray, const int &nmolecules, const int &boxside, const int &latticesize)
{
    const int box_area = std::pow(boxside, 2.0);
    const int cell_area = std::pow(latticesize, 2.0);
    const int nstates = box_area / cell_area;
    double s = 0.0;

    for (int i = 0; i < nstates; i++)
    {
        double prob = probability(i, parray, nmolecules, boxside, latticesize);
        if (prob < 1.0e-3)
        {
            continue;
        }
        s += -prob * std::log(prob);
    }

    return s;
}

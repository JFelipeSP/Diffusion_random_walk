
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

    std::mt19937 gen(SEED);
    std::string name;
    name = "datos.txt"; //Creaión del nombre del archivo de salida
    std::ofstream outfile(name);
    for (int ii = 0; ii <= NITERATIONS; ii += 100)
    {
        for (auto &molecule : bodies)
        {
            molecule.move(gen);
//           
//            if (ii%100000==0){
//                std::string name1;
//                name1 = "cordenadas/cordenadas_"+std::to_string(ii)+".txt"; //Creaión del nombre del archivo de salida
//                std::ofstream outfile1(name1);
//                outfile1 << molecule.x << "\t" << molecule.y << "\n";
//                outfile1.close();
//                }
            
        }
        double S = entropy(bodies, NMOLECULES, BOXSIDE, LATTICESIZE);
        outfile << ii << "\t" << S << "\n";
        
    }
    outfile.close();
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
            if (p.x == 100)
            {
                i_index -= 1;
            }
            //Consider the upper border as inside the box
            if (p.y == 100)
            {
                j_index -= 1;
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
        if (prob < 1.0e-10)
        {
            continue;
        }
        s += -prob * std::log(prob);
    }

    return s;
}

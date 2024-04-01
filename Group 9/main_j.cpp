#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include "Particle.hpp"
#include "entropy_prob.hpp"
#include "distancia.hpp"
//#include "Constante.hpp"
//#include "Presionparcial.hpp"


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

    const int STEP_SIZE = 1;
    const int NMOLECULES = parameters[0];
    const int LATTICESIZE = parameters[1];
    const int NITERATIONS = parameters[2];
    const int SEED = parameters[3];
    fin.close();

    std::vector<Particle> bodies_1;
    std::vector<Particle> bodies_2;
    std::vector<Particle> bodies_3;
    std::vector<Particle> bodies_4;
    bodies_1.resize(NMOLECULES);
    //bodies_2.resize(NMOLECULES);
    bodies_3.resize(NMOLECULES);
    bodies_4.resize(NMOLECULES);

    std::ofstream fout_1;
    std::ofstream fout_2;
    std::ofstream fout_3;
    std::ofstream fout_4;

    //Punto 2 340
    for (int BOXSIDE = 100; BOXSIDE <= 260; BOXSIDE += 20)
    {
        const int box_area = std::pow(BOXSIDE, 2);
        const int cell_area = std::pow(LATTICESIZE, 2);
        if (box_area % cell_area != 0)
        {
            std::cerr << "Please insert compatible values for the lattice size";
            return EXIT_FAILURE;
        }

        bodies_2.resize(NMOLECULES);

        std::string fname = "datos_" + std::to_string(BOXSIDE) + ".txt";
        fout_2.open(fname);
        std::mt19937 gen(SEED);
        for (int ii = 0; ii <= NITERATIONS; ii += 83)
        {
            for (auto &molecule : bodies_2)
            {
                molecule.move(gen, STEP_SIZE, BOXSIDE);
            }
            double S = entropy(bodies_2, NMOLECULES, BOXSIDE, LATTICESIZE);
            fout_2 << ii << "\t" << S << std::endl;
        }
        fout_2.close();
        bodies_2.clear();
        
    }

    const int BOXSIDE = 200;

    //Punto 1
    fout_1.open("datos_P1.txt");
    std::mt19937 gen(SEED);
    for (int ii = 0; ii < NITERATIONS; ii += 83)
    {
        for (auto &molecule : bodies_1)
        {
            molecule.move(gen, STEP_SIZE, BOXSIDE);
        }
        double S = entropy(bodies_1, NMOLECULES, BOXSIDE, LATTICESIZE);
        fout_1 << ii << "\t" << S << std::endl;
    }
    fout_1.close();

    //Punto 3
    fout_3.open("datos_P3.txt");
    for (int ii = 0; ii < NITERATIONS; ii += 42)
    {
        for (auto &molecule : bodies_3)
        {
            molecule.move(gen, STEP_SIZE, BOXSIDE);
        }
        double distan = dist(bodies_3,NMOLECULES);
        fout_3 << ii << "\t" << distan << std::endl;
    }
    fout_3.close();


    //Punto 4
    fout_4.open("datos_P4.txt");
	for (int i = 0; i < NITERATIONS; i++)
	{
		for (int j = 0; j < bodies_4.size(); j++)
		{
			bodies_4[j].move(gen, STEP_SIZE, BOXSIDE); // Generar un movimiento aleatorio
			
			//Descartar molecula si ésta entra al hueco
			if (bodies_4[j].y == BOXSIDE/2 && 49 >= bodies_4[j].x && bodies_4[j].x >= 39)
			{
				auto it = bodies_4.begin() + j;
				bodies_4.erase(it);
			}
		}
		//double cons = constante(i,bodies_4.size());		
		//double pp = presion_parcial(i,cons);
		fout_4 << i << "\t" << bodies_4.size() 
               //<<"\t"<<cons<<"\t"<<pp
               <<std::endl;
	}
	fout_4.close();

    return EXIT_SUCCESS;
}


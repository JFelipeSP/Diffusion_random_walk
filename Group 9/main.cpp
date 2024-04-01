#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include "Particle.hpp"
#include "entropy_prob.hpp"
#include "distancia.hpp"
#include "Constante.hpp"
#include "Presionparcial.hpp"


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
    std::vector<int> bodies_4(bodies.size(),1);  // Allocate space for copied vector
    //std::cout<<bodies_4[5]<<std::endl;

    std::ofstream fout;
    std::ofstream fout3;
    fout3.open("datos_punto4.txt");
    std::ofstream fout4;
    fout4.open("datos_P4.txt");
    std::mt19937 gen(SEED);
    int n_part=bodies.size();
    for (int BOXSIDE = 100; BOXSIDE <= 340; BOXSIDE += 20)
    {
        const int box_area = std::pow(BOXSIDE, 2);
        std::string fname = "datos_" + std::to_string(BOXSIDE) + ".txt";
        fout.open(fname);
        fout << 'iteración' << "\t" << 'entropía' << "\t" << "distacia RMS" << std::endl;
        std::mt19937 gen(SEED);
        for (int ii = 0; ii < NITERATIONS; ii += 83)
        {
            for (int j = 0; j < bodies.size(); j++)
            {
                bodies[j].move(gen, STEP_SIZE, BOXSIDE);
                //Descartar molecula si ésta entra al hueco punto 4
                if (bodies[j].y == BOXSIDE/2 && 49 >= bodies[j].x && bodies[j].x >= 39 && bodies_4[j]==1 && BOXSIDE==100)
                {
                    //auto it = moleculas.begin() + j;
                    //moleculas.erase(it);
                    bodies_4[j]=0;
                    n_part-=1;
                }
                    // Imprimir la posición de las moléculas
                if(BOXSIDE==100){
                    for (auto &p : bodies_4) {
                        if(p==1){
                            double con= constante(ii,n_part);
                            double pp=presion_parcial(ii,con);
                            fout3 <<ii<<"\t"<<con<<"\t"<<pp;
                            }
                        }
                }
            }
            double S = entropy(bodies, NMOLECULES, BOXSIDE, LATTICESIZE); //punto 1
            double distan = dist(bodies,NMOLECULES); //punto 3
            fout << ii << "\t" << S << distan << std::endl;
            //fout1 << ii << "\t" << distan << std::endl;
            if (BOXSIDE==100){
                fout4 << ii << "\t" << n_part << std::endl;
            }
            }
        fout.close();
        if (BOXSIDE==100){
            fout3.close();
            fout4.close();
        }
    }
    return EXIT_SUCCESS;
}


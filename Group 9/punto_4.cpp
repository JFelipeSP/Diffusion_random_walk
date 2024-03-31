#include <iostream>
#include <random>
#include <vector>
#include <cmath>
#include <fstream>
#include "Particle.hpp"


int main(int argc, char **argv)
{
	if (argc != 2)
    {
        std::cerr << "./punto_4.out input-file.txt" << std::endl;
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

	// Vector de moléculas
	std::vector<Particle> moleculas(NMOLECULES);
	std::mt19937 gen(SEED);

	// Simular el movimiento de las moléculas
	// Aqui el i significa el tiempo

	std::ofstream fout;
    fout.open("datos_P4.txt");
	for (int i = 0; i < NITERATIONS; i++)
	{
		for (int j = 0; j < moleculas.size(); j++)
		{
			moleculas[j].move(gen, STEP_SIZE, BOXSIDE); // Generar un movimiento aleatorio
			
			//Descartar molecula si ésta entra al hueco
			if (moleculas[j].y == BOXSIDE/2 && 49 >= moleculas[j].x && moleculas[j].x >= 39)
			{
				auto it = moleculas.begin() + j;
				moleculas.erase(it);
			}
		}
		fout << i << "\t" << moleculas.size() << std::endl;
	}
	fout.close();
	return 0;
}

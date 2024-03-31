#include <iostream>
#include <random>
#include <vector>
#include <fstream>
#include "Particle.hpp"
#include "Constante.hpp"
#include "Presionparcial.hpp"

int main(){

   std::string finput = "input.txt";
   std::ifstream fin(finput);

   std::vector<int> parameters;

   int parameter;

   while (fin >> parameter){
    
    parameters.push_back(parameter);
    
    }
   

    int BOXSIDE = 50;
    const int STEP_SIZE = 1;
    int NMOLECULES = parameters[0];
    const int LATTICESIZE = parameters[1];
    const int NITERATIONS = parameters[2];
    const int SEED = parameters[3];
    fin.close();


    std::vector<Particle> moleculas(NMOLECULES);

    std::ofstream fout;

    std::ofstream fout1;

    fout.open("datos_punto4.txt");

    std::mt19937 gen(SEED);
    
    // Inicializar las moléculas
    
    for (int i = 0; i < NMOLECULES; i++) {
    
    moleculas[i].x = rand() % BOXSIDE;
    moleculas[i].y = rand() % BOXSIDE;
    
    }

    // Simular el movimiento de las moléculas
    //Aqui el i significa el tiempo
    
    for (int i = 0; i < NITERATIONS ;i++){
      for (auto &particula : moleculas) {
        
        particula.move(gen,STEP_SIZE, BOXSIDE);// Generar un movimiento aleatorio  
        // Rebote en las paredes

        if (particula.x > BOXSIDE) {

            particula.x -= 2*STEP_SIZE;

        } else if (particula.x < 0) {
            
            particula.x += 2*STEP_SIZE;
        }

        if (particula.y > BOXSIDE){
            
            particula.y -= 2*STEP_SIZE;
                
        }else if (particula.y < 0){
            
            particula.x +=2* STEP_SIZE;
        }
        
        if (particula.y==49 && 49>=particula.x && particula.x>=39){

          NMOLECULES--;
          moleculas.resize(NMOLECULES);

      }
    }

    // Imprimir la posición de las moléculas
    for (int j = 0; j < NMOLECULES; j++) {

      double con= constante(i,moleculas.size());
      double pp=presion_parcial(i,con);
     fout <<i<<"\t"<<con<<"\t"<<pp;
    }
    std::cout << std::endl;
  }
  fout.close();
  return EXIT_SUCCESS;
}

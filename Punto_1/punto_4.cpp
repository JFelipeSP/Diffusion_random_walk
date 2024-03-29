#include <iostream>
#include <random>
#include <vector>
#include <cmath>
#include <fstream>
#include "Particle.hpp"

double constante (int a, int b){

    double t=a*(1.0);

    double N=b*(1.0);

    double f=((-1)*(t)/log(N));

    return f;
}


double presion_parcial(int t, float f){

    double pp=exp((-1)*(t)/f);

    return pp;
}


int main(){

    int BOXSIDE = 50;
    int STEP_SIZE = 1;
    int NMOLECULES = 400 ;
    int NITERATIONS = 10000;
    int SEED = 0;
    double pp;
    double con;


    std::vector<Particle> moleculas(NMOLECULES);

    std::mt19937 gen(SEED);
     // Vector de moléculas
    

  // Inicializar las moléculas
  for (int i = 0; i < NMOLECULES; i++) {
    moleculas[i].x = rand() % BOXSIDE;
    moleculas[i].y = rand() % BOXSIDE;
  }

  // Simular el movimiento de las moléculas
  //Aqui el i significa el tiempo

  for (int i = 0; i < NITERATIONS ;i++){
    for (auto &particula : moleculas) {
        
        particula.move(gen,STEP_SIZE);// Generar un movimiento aleatorio
        
        // Rebote en las paredes

        if (particula.x > BOXSIDE) {

            particula.x -= STEP_SIZE;

        } else if (particula.x < 0) {
            
            particula.x += STEP_SIZE;
        }


        if (particula.y > BOXSIDE){
            
            particula.y -= STEP_SIZE;
                
        }else if (particula.y < 0){
            
            particula.x += STEP_SIZE;
        }
        
        if (particula.y==49 && 49>=particula.x && particula.x>=39){

          NMOLECULES--;
          moleculas.resize(NMOLECULES);

      }
    }

    // Imprimir la posición de las moléculas
    for (int j = 0; j < NMOLECULES; j++) {

      con= constante(i,moleculas.size());
      pp=presion_parcial(i,con);
     std::cout << "el tiempo actual es "<<i<<" (" << moleculas[j].x << ", " << moleculas[j].y << ") la cantidad de particulas es: "<<moleculas.size()<<" la constante es: "<<con<<" y el numero de particulas es: "<<pp;
    }
    std::cout << std::endl;
  }

  return 0;
}

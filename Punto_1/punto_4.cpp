#include <iostream>
#include <random>
#include <vector>
#include <cmath>

using namespace std;


const int Lx = 50; // Ancho del espacio
const int Ly = 50; // Alto del espacio

struct Molecula {
  int x;
  int y;
};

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


int main() {

  int  N = 100; // Número de moléculas

  double pp;

  double con;


  // Generador de números aleatorios
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<> dist(-1, 1);

  // Vector de moléculas
  vector<Molecula> moleculas(N);

  // Inicializar las moléculas
  for (int i = 0; i < N; i++) {
    moleculas[i].x = rand() % Lx;
    moleculas[i].y = rand() % Ly;
  }

  // Simular el movimiento de las moléculas
  for (int i = 0; i < 10; i++) {

    // Mover cada molécula
    for (int j = 0; j < N; j++) {

      // Generar un movimiento aleatorio
      int dx = dist(gen);
      int dy = dist(gen);

      // Actualizar la posición
      moleculas[j].x += dx;
      moleculas[j].y += dy;

      // Rebote en las paredes
      if (moleculas[j].x < 0) {
        moleculas[j].x = -dx;
      } else if (moleculas[j].x >= Lx) {
        moleculas[j].x = Lx - dx;
      }

      if (moleculas[j].y < 0) {
        moleculas[j].y = -dy;
      } else if (moleculas[j].y >= Ly) {
        moleculas[j].y = Ly - dy;
      }

      if (moleculas[j].x==49 && 49>=moleculas[j].y && moleculas[j].x>=39){

          N--;
          moleculas.resize(N);

      }
    }

    // Imprimir la posición de las moléculas
    for (int j = 0; j < N; j++) {

      con= constante(i,moleculas.size());
      pp=presion_parcial(i,con);
      cout << "el tiempo actual es "<<i<<" (" << moleculas[j].x << ", " << moleculas[j].y << ") el tamaño actual es: "<<moleculas.size()<<" la constante es: "<<con<<" y el numero de particulas es: "<<pp;
    }
    cout << endl;
  }

  return 0;
}

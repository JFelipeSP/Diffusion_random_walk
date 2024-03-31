#pragma once
#include <cmath>

double constante (int a, int b){

    double t=a*(1.0);

    double N=b*(1.0);

    double f=((-1)*(t)/log(N));

    return f;
}

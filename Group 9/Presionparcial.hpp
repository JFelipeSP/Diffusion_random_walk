#pragma once
#include <cmath>

double presion_parcial(int t, float f){

    double pp=exp((-1)*(t)/f);

    return pp;
}

#pragma once
#include "vect.h"
#include "matrix.h"
#ifndef PUNTO_H
#define PUNTO_H
using namespace std;


class Punto {
private:
	double x, y, z;
public:
	Punto(double a, double b, double c);
	Punto();
	double getx();
	double gety();
	double getz();
	Punto add(Punto p);
	Punto add(Vect v);
	Vect minus(Punto p);
	Matrix tomatrix();
	Matrix tohmatrix();
};

#endif
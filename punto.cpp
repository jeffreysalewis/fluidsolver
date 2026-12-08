#include "punto.h"

//using namespace std;

Punto::Punto(double a, double b, double c) {
	x = a;
	y = b;
	z = c;
}

Punto::Punto() {
	x = 0;
	y = 0;
	z = 0;
}

double Punto::getx() {
	return x;
}

double Punto::gety() {
	return y;
}

double Punto::getz() {
	return z;
}

Punto Punto::add(Punto p) {
	return Punto(x + p.getx(), y + p.gety(), z + p.getz());
}

Punto Punto::add(Vect v) {
	return Punto(x + v.getx(), y + v.gety(), z + v.getz());
}

Vect Punto::minus(Punto p) {
	return Vect(x - p.getx(), y - p.gety(), z - p.getz());
}

Matrix Punto::tomatrix() {
	return Matrix({{x},{y},{z}});
}

Matrix Punto::tohmatrix() {
	return Matrix({ {x},{y},{z},{1} });
}
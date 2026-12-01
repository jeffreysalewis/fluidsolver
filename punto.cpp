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

Vect Punto::minus(Punto p) {
	return Vect(x - p.getx(), y - p.gety(), z - p.getz());
}

//bool Punto::operator==(const Punto& other) {
//	if (x != other.x) {
//		return false;
//	}
//	if (y != other.y) {
//		return false;
//	}
//	if (z != other.z) {
//		return false;
//	}
//	return true;
//}
//
//bool Punto::operator<(const Punto& other) {
//	if (x < other.x) {
//		return true;
//	}
//	else if (x > other.x) {
//		return false;
//	}
//	if (y < other.y) {
//		return true;
//	}
//	else if (y > other.y) {
//		return false;
//	}
//	if (z < other.z) {
//		return true;
//	}
//	else if (z > other.z) {
//		return false;
//	}
//	return false;
//}

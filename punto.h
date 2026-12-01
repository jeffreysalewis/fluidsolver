#pragma once
#include "vect.h"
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
	Vect minus(Punto p);
	/*bool operator==(const Punto& other);
	bool operator<(const Punto& other);*/
};
//template <>
//struct std::hash<Punto>
//{
//	std::size_t operator()(const Punto& p) const
//	{
//		using std::size_t;
//		using std::hash;
//
//		return ((hash<double>()(p.x)
//			^ (hash<double>()(p.y) << 1)) >> 1)
//			^ (hash<double>()(p.z) << 1);
//	}
//};
#endif
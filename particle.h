#pragma once

#include "punto.h"

#ifndef PARTICLE_H
#define PARTICLE_H


class Particle {
private:
	Punto p;
	Vect cd;
public:
	Particle();
	Particle(double x, double y, double z);
	Particle(Punto pt);
	void setpunto(Punto pt);
	Punto getpunto();
	Vect getcolor();
	void move(Vect v, double dt);
};
#endif
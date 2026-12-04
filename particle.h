#pragma once

#include "punto.h"

#ifndef PARTICLE_H
#define PARTICLE_H


class Particle {
private:
	Punto p;
public:
	Particle();
	Particle(double x, double y, double z);
	Particle(Punto pt);
	Punto getpunto();
};
#endif
#include "particle.h"
#include <cmath>

using namespace std;

Particle::Particle() {
	p = Punto();
	cd = Vect(0, 0, 255);
}

Particle::Particle(double x, double y, double z) {
	p = Punto(x, y, z);
	cd = Vect(0, 255, 255);
}

Particle::Particle(Punto pt) {
	p = pt;
	cd = Vect(0, 255, 255);
}

Punto Particle::getpunto() {
	return p;
}

Vect Particle::getcolor() {
	return cd;
}
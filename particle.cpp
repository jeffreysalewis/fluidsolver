#include "particle.h"
#include <cmath>

using namespace std;

Particle::Particle() {
	p = Punto();
	cd = Vect(0, 0, 255);
}

Particle::Particle(double x, double y, double z) {
	p = Punto(x, y, z);
	cd = Vect(0, 0, 255);
}

Particle::Particle(Punto pt) {
	p = pt;
	cd = Vect(0, 0, 255);
}

void Particle::setpunto(Punto pt) {
	p = pt;
}

Punto Particle::getpunto() {
	return p;
}

Vect Particle::getcolor() {
	return cd;
}

void Particle::move(Vect v, double dt) {
	p = p.add(v.multiply(dt));
	cd = Vect(0, min(v.getlen()*25, 255.0), 255);
}
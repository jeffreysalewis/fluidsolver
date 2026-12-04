#include "particle.h"
#include <cmath>

using namespace std;

Particle::Particle() {
	p = Punto();
}

Particle::Particle(double x, double y, double z) {
	p = Punto(x, y, z);
}

Particle::Particle(Punto pt) {
	p = pt;
}

Punto Particle::getpunto() {
	return p;
}

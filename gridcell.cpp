#include "gridcell.h"
#include <cmath>

using namespace std;

GridCell::GridCell() {
	p = 0;
	u = Vect();
	identity = -1; //0 is air, 1 is fluid, 2 is solid, -1 is null
	layer = 0;
}

void GridCell::setu(Vect v) {
	u = v;
}

Vect GridCell::getu() {
	return u;
}

void GridCell::setidentity(int i) {
	identity = i;
}

int GridCell::getidentity() {
	return identity;
}

void GridCell::setlayer(int l) {
	layer = l;
}

int GridCell::getlayer() {
	return layer;
}

string GridCell::print() {
	return "this part works!";
}

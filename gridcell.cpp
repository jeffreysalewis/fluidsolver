#include "gridcell.h"
#include <cmath>

using namespace std;

GridCell::GridCell() {
	p = 0;
	u = Vect();
	tempu = Vect();
	istempu = false;
	identity = -1; //0 is air, 1 is fluid, 2 is solid, -1 is null
	layer = 0;
}

void GridCell::setu(Vect v) {
	u = v;
}

Vect GridCell::getu() {
	return u;
}

void GridCell::settempu(Vect v) {
	tempu = v;
}

Vect GridCell::gettempu() {
	return tempu;
}

void GridCell::setistempu(bool b) {
	istempu = b;
}

bool GridCell::getistempu() {
	return istempu;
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

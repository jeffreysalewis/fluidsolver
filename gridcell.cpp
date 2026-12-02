#include "gridcell.h"
#include <cmath>

using namespace std;

GridCell::GridCell() {
	p = 0;
	u = Vect();
	identity = 0; //0 is air 1 is fluid -1 is solid
}

string GridCell::print() {
	return "this part works!";
}

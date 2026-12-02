#pragma once

#include "vect.h"

#ifndef GRIDCELL_H
#define GRIDCELL_H
using namespace std;
#include <string>


class GridCell {
private:
	double p;
	Vect u;
	int identity;
public:
	GridCell();
	string print();
};
#endif
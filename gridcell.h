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
	int layer;
public:
	GridCell();
	void setu(Vect v);
	Vect getu();
	void setidentity(int i);
	int getidentity();
	void setlayer(int l);
	int getlayer();
	string print();
};
#endif
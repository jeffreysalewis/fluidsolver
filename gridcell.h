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
	Vect tempu;
	bool istempu;
	int identity;
	int layer;
	int num;
public:
	GridCell();
	void setp(double pressure);
	double getp();
	void setu(Vect v);
	Vect getu();
	void settempu(Vect v);
	Vect gettempu();
	void setistempu(bool b);
	bool getistempu();
	void setidentity(int i);
	int getidentity();
	void setlayer(int l);
	int getlayer();
	void setnum(int n);
	int getnum();
	string print();
};
#endif
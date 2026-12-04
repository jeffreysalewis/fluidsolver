#pragma once
#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
using namespace std;


class Matrix {
private:
	vector<vector<double>> m;
public:
	Matrix();
	Matrix(vector<vector<double>> matrix);
	int getlength();
	int getheight();
	Matrix multiply(Matrix otra);
};
#endif
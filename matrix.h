#pragma once
#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
using namespace std;


class Matrix {
private:
	vector<vector<double>> mtx;
public:
	Matrix();
	Matrix(vector<vector<double>> matrix);
	Matrix(int size);
	int getlength();
	int getheight();
	vector<vector<double>> getmatrix();
	Matrix multiply(Matrix otra);
	void print();
};
#endif
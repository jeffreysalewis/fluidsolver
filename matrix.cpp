#include "matrix.h"
#include <cmath>

Matrix::Matrix() {
	m = {};
}

Matrix::Matrix(vector<vector<double>> matrix) {
	m = matrix;
}

int Matrix::getlength() {
	return m.size(); //double check this might need to swap
}

int Matrix::getheight() {
	return m.at(0).size(); //double check this
}

Matrix Matrix::multiply(Matrix otra) {
	return Matrix();
}
#include "matrix.h"
#include <cmath>
#include <iostream>

Matrix::Matrix() {
	mtx = {};
}

Matrix::Matrix(vector<vector<double>> matrix) {
	mtx = matrix;
}

int Matrix::getlength() {
	return mtx.size(); //double check this might need to swap
}

int Matrix::getheight() {
	return mtx[0].size(); //double check this
}

vector<vector<double>> Matrix::getmatrix() {
	return mtx;
}

Matrix Matrix::multiply(Matrix otra) {
	int n = mtx.size();
	int m = mtx[0].size();
	vector<vector<double>> otramtx = otra.getmatrix();
	int	q = otramtx[0].size();
	vector<vector<double>> ans(n, vector<double>(q, 0));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < q; j++) {
			for (int k = 0; k < m; k++) {
				ans[i][j] += mtx[i][k] * otramtx[k][j];
			}
		}
	}
	return Matrix(ans);
}

void Matrix::print() {
	for (int i = 0; i < mtx.size(); i++) {
		for (int j = 0; j < mtx[0].size(); j++) {
			std::cout << mtx[i][j] << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}
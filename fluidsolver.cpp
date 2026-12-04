#include "fluidsolver.h"
#include "gridcell.h"
#include "particle.h"
#include "punto.h"
#include "vect.h"
#include "matrix.h"

#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map> //hash table
//#include<thread>
using namespace std;

const int width = 640;
const int height = 360;
int img[height][width][3];
int back[3] = { 23, 23, 23 };

struct ThreeDInt
{
    int x, y, z;
};

bool operator==(const ThreeDInt& a, const ThreeDInt& b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

struct ThreeDIntHash {
    size_t operator()(const ThreeDInt& a) const {
        return 541 * a.x + 79 * a.y + 31 * a.z;
    }
};

int main()
{
    double dt = 1.0 / 24;
    int numframes = 24;
    double time = 0;
    vector<Particle> particles = {};
    unordered_map<ThreeDInt, GridCell, ThreeDIntHash> mactable;
    mactable[{1, 2, 3}] = GridCell();
    std::cout << mactable.at({1,2,3}).print() << std::endl;
    vector<vector<double>> am = {
        {1,2,3},
        {4,5,6},
        {7,8,9}
    };
    vector<vector<double>> bm = {
        {1},
        {2},
        {3}
    };
    Punto z = Punto(2, 2, 3);
    Matrix a = Matrix(am);
    Matrix b = Matrix(bm);
    Matrix res = a.multiply(z.tomatrix());
    /*a.print();
    b.print();
    z.tomatrix().print();*/
    res.print();
    /*std::cout << res.getmatrix()[0][0] << std::endl;
    std::cout << res.getmatrix()[1][0] << std::endl;
    std::cout << res.getmatrix()[2][0] << std::endl;*/
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            img[i][j][0] = back[0];
            img[i][j][1] = back[1];
            img[i][j][2] = back[2];
        }
    }
    //for (int f = 0; f < numframes; f++) {
    //    time += dt;
    //    for (int i = 0; i < height; i++) {
    //        for (int j = 0; j < width; j++) {
    //            img[i][j][0] = back[0];
    //            img[i][j][1] = back[1];
    //            img[i][j][2] = back[2];
    //        }
    //    }
    //    for (auto &p : particles) {
    //        //put 3d pt to screenspace logic here
    //    }
    //    string framenum;
    //    if (f < 10) {
    //        framenum = "000" + to_string(f);
    //    }
    //    else if (f < 100) {
    //        framenum = "00" + to_string(f);
    //    }
    //    else if (f < 1000) {
    //        framenum = "0" + to_string(f);
    //    }
    //    else {
    //        framenum = "" + to_string(f);
    //    }
    //    string filename = "fluidsolve_12_01_26_" + framenum + ".ppm";
    //    ofstream Render(filename);
    //    Render << "P3\n";
    //    Render << width << " " << height << "\n";
    //    Render << "255\n";
    //    for (int i = 0; i < height; i++) {
    //        for (int j = 0; j < width; j++) {
    //            Render << img[i][j][0] << " " << img[i][j][1] << " " << img[i][j][2] << "  ";
    //        }
    //        Render << "\n";
    //    }
    //    Render.close();
    //}
    std::cout << "\nthis is a fluid solver that i made!\n" << endl;
    return 0;
}
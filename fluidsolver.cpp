#include "fluidsolver.h"
#include "gridcell.h"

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

int main()
{
    double dt = 1.0 / 24;
    int numframes = 24;
    unordered_map<int, GridCell> mactable;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            img[i][j][0] = back[0];
            img[i][j][1] = back[1];
            img[i][j][2] = back[2];
        }
    }
    for (int f = 0; f < numframes; f++) {
        string framenum;
        if (f < 10) {
            framenum = "000" + to_string(f);
        }
        else if (f < 100) {
            framenum = "00" + to_string(f);
        }
        else if (f < 1000) {
            framenum = "0" + to_string(f);
        }
        else {
            framenum = "" + to_string(f);
        }
        string filename = "fluidsolve_11_10_26_" + framenum + ".ppm";
        ofstream Render(filename);
        Render << "P3\n";
        Render << width << " " << height << "\n";
        Render << "255\n";
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                Render << img[i][j][0] << " " << img[i][j][1] << " " << img[i][j][2] << "  ";
            }
            Render << "\n";
        }
        Render.close();
    }
    cout << "\nthis is a fluid solver that i made!\n" << endl;
    return 0;
}
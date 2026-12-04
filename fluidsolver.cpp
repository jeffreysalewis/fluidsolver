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
    int numframes = 2;
    double time = 0;
    Punto pat = Punto();
    Punto pfrom = Punto(0, 0, 1);
    Vect vup = Vect(0, 1, 0);
    Vect e3 = pat.minus(pfrom).normalize();
    Vect e1 = e3.cross(vup).normalize();
    Vect e2 = e1.cross(e3).normalize();
    Matrix camtrans = Matrix({
        {1, 0, 0, -1*pfrom.getx()},
        {0, 1, 0, -1*pfrom.gety()},
        {0, 0, 1, -1*pfrom.getz()},
        {0, 0, 0, 1}
        });
    Matrix camrot = Matrix({
        {e1.getx(), e1.gety(), e1.getz(), 0},
        {e2.getx(), e2.gety(), e2.getz(), 0},
        {e3.getx(), e3.gety(), e3.getz(), 0},
        {0, 0, 0, 1}
        });
    //Matrix camrot = Matrix(4);
    Matrix world2cam = camrot.multiply(camtrans);
    double fov = 90;
    double ar = width / ((double)height);
    double zoomy = 1/tan(fov/2.0);
    double zoomx = zoomy/ar;
    double near = 0.1;
    double far = 100;
    Matrix clipmtx = Matrix({
        {zoomx, 0, 0, 0},
        {0, zoomy, 0, 0},
        {0, 0, (far+near)/(far-near), (-2.0*near*far)/(far-near)},
        {0, 0, 1.0, 0}
        });
    Matrix projmtx = clipmtx.multiply(world2cam);
    Matrix screenspace = Matrix({
        {width/2.0, 0 , width/2.0},
        {0, height/-2.0, height/2.0}, 
        {0, 0, 1}
        });
    vector<Particle> particles = {};
    particles.push_back(Particle(0, 0, 0));
    particles.push_back(Particle(0, 0.2, 0));
    particles.push_back(Particle(0.3, 0.1, -0.2));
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
    /*for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            img[i][j][0] = back[0];
            img[i][j][1] = back[1];
            img[i][j][2] = back[2];
        }
    }*/
    for (int f = 0; f < numframes; f++) {
        time += dt;
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                img[i][j][0] = back[0];
                img[i][j][1] = back[1];
                img[i][j][2] = back[2];
            }
        }
        for (auto& p : particles) {
            //put 3d pt to screenspace logic here
            Matrix ppt = p.getpunto().tohmatrix();
            Matrix xyzw = projmtx.multiply(ppt);
            //clip test goes here
            double thex = xyzw.getmatrix()[0][0];
            double they = xyzw.getmatrix()[1][0];
            double thez = xyzw.getmatrix()[2][0];
            double thew = xyzw.getmatrix()[3][0];
            if (thex > -1*thew && thex < thew && they > -1 * thew && they < thew && thez > -1 * thew && thez < thew) {
                Matrix xy = Matrix({
                    {thex / thew},
                    {they / thew},
                    {1}
                    });
                Matrix pixel = screenspace.multiply(xy);
                int px = (int)pixel.getmatrix()[0][0];
                int py = (int)pixel.getmatrix()[1][0];
                img[py][px][0] = p.getcolor().getx();
                img[py][px][1] = p.getcolor().gety();
                img[py][px][2] = p.getcolor().getz();
                //might want to add extra dimension here for distance testing
            }
        }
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
        string filename = "fluidsolve_12_04_26_" + framenum + ".ppm";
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
    std::cout << "\nthis is a fluid solver that i made!\n" << endl;
    return 0;
}
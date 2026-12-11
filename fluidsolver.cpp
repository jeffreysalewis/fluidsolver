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
#include <Eigen/Sparse> //eigen 5.0.1
#include <Eigen/IterativeLinearSolvers>
//#include<thread>
using namespace std;
using Eigen::MatrixXd;
using Eigen::VectorXd;
using Eigen::SparseMatrix;
using Eigen::BiCGSTAB;
using Eigen::ConjugateGradient;

const int width = 640;
const int height = 360;
int img[height][width][4];
int back[3] = { 23, 23, 23 };
double kcfl = 3.0;
int simbox[3] = {17, 17, 17};
int steps = 9;
double dt = (1.0 / 24) / steps;
int h = 1;
double patm = 1.0;
//double h = 1.0; //cell width

//struct ThreeDInt
//{
//    int x, y, z;
//};
//
//bool operator==(const ThreeDInt& a, const ThreeDInt& b) {
//    return a.x == b.x && a.y == b.y && a.z == b.z;
//}
//
//struct ThreeDIntHash {
//    size_t operator()(const ThreeDInt& a) const {
//        return 541 * a.x + 79 * a.y + 31 * a.z;
//    }
//};

int main()
{
    int numframes = 45 * steps;
    double time = 0;
    Punto pat = Punto();
    Punto pfrom = Punto(0, 0, 22);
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
    double far = 200;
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
    particles.push_back(Particle(0, 1, 0));
    particles.push_back(Particle(3, 1, -1));
    particles.push_back(Particle(-2, 0, -2));
    for (int i = 0; i < 75; i++) {
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k < 35; k++) {
                particles.push_back(Particle(i/8.0, j/8.0, k/10.0));
                particles.push_back(Particle(i / 8.0, j / 8.0 + 1, k / 8.0));
            }
        }
    }
    unordered_map<ThreeDInt, GridCell, ThreeDIntHash> mactable;
    //mactable[{1, 2, 3}] = GridCell();
    //std::cout << mactable.at({1,2,3}).print() << std::endl;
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
    Punto z = Punto(4, 2, 4);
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
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                img[i][j][0] = back[0];
                img[i][j][1] = back[1];
                img[i][j][2] = back[2];
                img[i][j][3] = far * 100;
            }
        }
        fluiddynamicsalgo(mactable, particles, time);
        if (f % steps == 0) {
            std::cout << mactable.size() << std::endl;
            for (auto& p : particles) {
                //put 3d pt to screenspace logic here
                Matrix ppt = p.getpunto().tohmatrix();
                Matrix xyzw = projmtx.multiply(ppt);
                //clip test goes here
                double thex = xyzw.getmatrix()[0][0];
                double they = xyzw.getmatrix()[1][0];
                double thez = xyzw.getmatrix()[2][0];
                double thew = xyzw.getmatrix()[3][0];
                if (thex > -1 * thew && thex < thew && they > -1 * thew && they < thew && thez > -1 * thew && thez < thew) {
                    Matrix xy = Matrix({
                        {thex / thew},
                        {they / thew},
                        {1}
                        });
                    Matrix pixel = screenspace.multiply(xy);
                    int px = (int)pixel.getmatrix()[0][0];
                    int py = (int)pixel.getmatrix()[1][0];
                    if (p.getpunto().getz() < img[py][px][3]) {
                        img[py][px][0] = (int)p.getcolor().getx();
                        img[py][px][1] = (int)p.getcolor().gety();
                        img[py][px][2] = (int)p.getcolor().getz();
                        //might want to add extra dimension here for distance testing
                        img[py][px][3] = (int)(p.getpunto().getz()*100);
                    }
                }
            }
            int frame = f / steps;
            string framenum;
            if (frame < 10) {
                framenum = "000" + to_string(frame);
            }
            else if (frame < 100) {
                framenum = "00" + to_string(frame);
            }
            else if (frame < 1000) {
                framenum = "0" + to_string(frame);
            }
            else {
                framenum = "" + to_string(frame);
            }
            string filename = "fluidsolve_12_11_26_" + framenum + ".ppm";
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
        time += dt;
    }
    std::cout << "\nthis is a fluid solver that i made!\n" << endl;
    return 0;
}

void fluiddynamicsalgo(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, vector<Particle>& particles, double time) {
    //calc timestep (might be ok just setting this?)
    dynamicgridupdate(mactable, particles);
    //advace velocity field
    //apply convection w/ backwards particle trace
    for (auto& grid : mactable) {
        mactable[grid.first].setistempu(false);
        Punto y = traceparticle(grid.first.x, grid.first.y, grid.first.z, dt, mactable); //time might need to be dt instead
        if (mactable.find({ (int)y.getx(), (int)y.gety(), (int)y.getz() }) != mactable.end()) {
            mactable[grid.first].settempu(mactable[{ (int)y.getx(), (int)y.gety(), (int)y.getz() }].getu());
            mactable[grid.first].setistempu(true);
        }
        //might need an else but ill hold off for now
    }
    for (auto& grid : mactable) {
        if (mactable[grid.first].getistempu()) {
            mactable[grid.first].setu(mactable[grid.first].gettempu());
            mactable[grid.first].setistempu(false);
        }
    }
    //apply external forces
    applyexternalforces(mactable, time);
    //apply viscosity
    applyviscosity(mactable);
    //calculate pressure to satisfy delta dot u = 0
    calcpressure(mactable);
    //apply pressure
    applypressure(mactable);
    //extrapolate fluid velocities into buffer zone
    extrapolatefluidvelocities(mactable);
    //set solid cell velocities to 0 (note: also need to make sure neighbors also have the connecting v's zeroed out
    for (auto& grid : mactable) {
        if (grid.second.getidentity() == 2) {
            grid.second.setu(Vect());
        }
        else {
            if (mactable.find({ grid.first.x + 1, grid.first.y, grid.first.z }) != mactable.end()) {
                if (mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getidentity() == 2) {
                    if (mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getu().getx() > 0) {
                        mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].setu(Vect(0, mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getu().gety(), mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getu().getz()));
                    }
                }
            }
            if (mactable.find({ grid.first.x, grid.first.y + 1, grid.first.z }) != mactable.end()) {
                if (mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getidentity() == 2) {
                    if (mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getu().gety() > 0) {
                        mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].setu(Vect(mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getu().getx(), 0, mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getu().getz()));
                    }
                }
            }
            if (mactable.find({ grid.first.x, grid.first.y, grid.first.z + 1 }) != mactable.end()) {
                if (mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getidentity() == 2) {
                    if (mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getu().getz() > 0) {
                        mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].setu(Vect(mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getu().getx(), mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getu().gety(), 0));
                    }
                }
            }
            if (mactable.find({ grid.first.x - 1, grid.first.y, grid.first.z }) != mactable.end()) {
                if (mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getidentity() == 2) {
                    if (mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getu().getx() < 0) {
                        mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].setu(Vect(0, mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getu().gety(), mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getu().getz()));
                    }
                }
            }
            if (mactable.find({ grid.first.x, grid.first.y - 1, grid.first.z }) != mactable.end()) {
                if (mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getidentity() == 2) {
                    if (mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getu().gety() < 0) {
                        mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].setu(Vect(mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getu().getx(), 0, mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getu().getz()));
                    }
                }
            }
            if (mactable.find({ grid.first.x, grid.first.y, grid.first.z - 1 }) != mactable.end()) {
                if (mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getidentity() == 2) {
                    if (mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getu().getz() < 0) {
                        mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].setu(Vect(mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getu().getx(), mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getu().gety(), 0));
                    }
                }
            }
        }
    }
    //move particles runge kutta 2
    for (auto& p : particles) {
        Vect u = mactable[{(int)p.getpunto().getx(), (int)p.getpunto().gety(), (int)p.getpunto().getz()}].getu();
        Punto halfeuler = p.getpunto().add(u.multiply(dt/2.0));
        Vect newu = mactable[{(int)halfeuler.getx(), (int)halfeuler.gety(), (int)halfeuler.getz()}].getu();
        p.move(newu, dt);
    }
}

void dynamicgridupdate(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, vector<Particle>& particles) {
    for (auto& grid : mactable) {
        //set layer field of all cells to -1
        grid.second.setlayer(-1);
    }
    //update cells that have fluid
    for (int i = 0; i < particles.size(); i++) {
        Punto location = particles[i].getpunto();
        const ThreeDInt l = { (int)location.getx(), (int)location.gety(), (int)location.getz() };
        auto found = mactable.find(l);
        //if cell don't exist where particle is
        if (found == mactable.end()) {
            mactable[l] = GridCell();
            mactable[l].setidentity(1); //set identity to fluid
            mactable[l].setlayer(0);
        }
        else if (abs(l.x) < simbox[0] && l.y > -1*simbox[1] && abs(l.z) < simbox[2]) {
            mactable[l].setidentity(1); //set identity to fluid
            mactable[l].setlayer(0);
        }
    }
    //create buffer zone around fluid
    for (int i = 1; i < max(2.0, kcfl); i++) {
        //for each fluid or air cell, such that its layer == i - 1
        for (auto& grid : mactable) {
            if (grid.second.getlayer() == i - 1) {
                ThreeDInt neighbor[6] = { {grid.first.x + 1, grid.first.y, grid.first.z}, {grid.first.x - 1, grid.first.y, grid.first.z}, {grid.first.x, grid.first.y + 1, grid.first.z}, {grid.first.x, grid.first.y - 1, grid.first.z}, {grid.first.x, grid.first.y, grid.first.z + 1}, {grid.first.x, grid.first.y, grid.first.z - 1} };
                for (int j = 0; j < 6; j++) {
                    //if neighbor exists in mactable
                    if (mactable.find(neighbor[j]) != mactable.end()) {
                        //if neighbor's layer is -1 and neighbor is not solid
                        if (mactable[neighbor[j]].getlayer() == -1 && mactable[neighbor[j]].getidentity() < 2) {
                            //set cell to air
                            mactable[neighbor[j]].setidentity(0);
                            mactable[neighbor[j]].setlayer(i);
                        }
                    }
                    else {
                        mactable[neighbor[j]] = GridCell();
                        mactable[neighbor[j]].setlayer(i);
                        //if neighbor is in sim bounds
                        if (abs(neighbor[j].x) < simbox[0] && neighbor[j].y > (-1 * simbox[1]) && abs(neighbor[j].z) < simbox[2]) {
                            //set air
                            mactable[neighbor[j]].setidentity(0);
                        }
                        else {
                            //set solid
                            mactable[neighbor[j]].setidentity(2);
                        }
                    }
                }
            }
        }
    }
    vector<ThreeDInt> trash;
    for (auto& grid : mactable) {
        //delete all cells with layer -1
        if (grid.second.getlayer() == -1) {
            trash.push_back(grid.first);
            //mactable.erase(grid.first);
        }
    }
    for (int i = 0; i < trash.size(); i++) {
        mactable.erase(trash[i]);
    }
}

Punto traceparticle(double x, double y, double z, double t, unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable) {
    Vect v = getvelocity(x, y, z, mactable);
    v = getvelocity(x + 0.5 * t * v.getx(), y + 0.5 * t * v.gety(), z + 0.5 * t * v.getz(), mactable);
    Vect delta = v.multiply(t);
    return Punto(x + delta.getx(), y + delta.gety(), z + delta.getz());
}

Vect getvelocity(double x, double y, double z, unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable) {
    //would divide xyz by h but since h is 1 leaving this out
    double vx = getinterpolatedval(x/h, y/h-0.5, z/h-0.5, 0, mactable);
    double vy = getinterpolatedval(x/h-0.5, y/h, z/h-0.5, 1, mactable);
    double vz = getinterpolatedval(x/h-0.5, y/h-0.5, z/h, 2, mactable);
    Vect v = Vect(vx, vy, vz);
    return v;
}

double getinterpolatedval(double x, double y, double z, int index, unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable) {
    int i = (int)x;
    int j = (int)y;
    int k = (int)z;
    double ival = 0;
    if (mactable.find({ i, j, k }) != mactable.end()) {
        ival += (i + 1 - x) * (j + 1 - y) * (k + 1 - z) * mactable[{i, j, k}].getu().toarr()[index];
    }
    if (mactable.find({ i + 1, j, k }) != mactable.end()) {
        ival += (x - i) * (j + 1 - y) * (k + 1 - z) * mactable[{i + 1, j, k}].getu().toarr()[index];
    }
    if (mactable.find({ i, j + 1, k }) != mactable.end()) {
        ival += (i + 1 - x) * (y - j) * (k + 1 - z) * mactable[{i, j + 1, k}].getu().toarr()[index];
    }
    if (mactable.find({ i + 1, j + 1, k }) != mactable.end()) {
        ival += (x - i) * (y - j) * (k + 1 - z) * mactable[{i + 1, j + 1, k}].getu().toarr()[index];
    }
    if (mactable.find({ i, j, k + 1 }) != mactable.end()) {
        ival += (i + 1 - x) * (j + 1 - y) * (z - k) * mactable[{i, j, k + 1}].getu().toarr()[index];
    }
    if (mactable.find({ i + 1, j, k + 1 }) != mactable.end()) {
        ival += (x - i) * (j + 1 - y) * (z - k) * mactable[{i + 1, j, k + 1}].getu().toarr()[index];
    }
    if (mactable.find({ i, j + 1, k + 1 }) != mactable.end()) {
        ival += (i + 1 - x) * (y - j) * (z - k) * mactable[{i, j + 1, k + 1}].getu().toarr()[index];
    }
    if (mactable.find({ i + 1, j + 1, k + 1 }) != mactable.end()) {
        ival += (x - i) * (y - j) * (z - k) * mactable[{i + 1, j + 1, k + 1}].getu().toarr()[index];
    }
    return ival;
}

void applyexternalforces(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, double time) {
    Vect gravity = Vect(0, -18 * dt, 0);
    for (auto& grid : mactable) {
        Vect whirl = Vect(-1 * grid.first.x, 0, -1 * grid.first.z);
        whirl = whirl.multiply(dt*0.5);
        grid.second.setu(grid.second.getu().add(gravity).add(whirl));
    }
}

void applyviscosity(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable) {
    double kineviscosity = 0.1;
    if (kineviscosity == 0) {
        return;
    }
    Vect lapacian = Vect();
    for (auto& grid : mactable) {
        lapacian = Vect(scalarlaplacian(mactable, grid.first, 0), scalarlaplacian(mactable, grid.first, 1), scalarlaplacian(mactable, grid.first, 2));
        mactable[grid.first].settempu(lapacian.multiply(kineviscosity).multiply(dt));
    }
    for (auto& grid : mactable) {
        mactable[grid.first].setu(mactable[grid.first].gettempu().add(mactable[grid.first].getu()));
        //mactable[grid.first].setu(mactable[grid.first].getu().add(mactable[grid.first].getu()));
    }
}

double scalarlaplacian(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, ThreeDInt grid, int index) {
    if (mactable[grid].getidentity() == 1) {
        int numx = 0;
        int numy = 0;
        int numz = 0;
        double avgx = 0;
        double avgy = 0;
        double avgz = 0;
        if (mactable.find({ grid.x + 1, grid.y, grid.z }) != mactable.end()) {
            if (mactable[{grid.x + 1, grid.y, grid.z}].getidentity() == 1) {
                avgx += mactable[{grid.x + 1, grid.y, grid.z}].getu().getx();
                numx++;
            }
        }
        if (mactable.find({ grid.x, grid.y + 1, grid.z }) != mactable.end()) {
            if (mactable[{grid.x, grid.y + 1, grid.z}].getidentity() == 1) {
                avgy += mactable[{grid.x, grid.y + 1, grid.z}].getu().gety();
                numy++;
            }
        }
        if (mactable.find({ grid.x, grid.y, grid.z + 1 }) != mactable.end()) {
            if (mactable[{grid.x, grid.y, grid.z + 1}].getidentity() == 1) {
                avgz += mactable[{grid.x, grid.y, grid.z + 1}].getu().getz();
                numz++;
            }
        }
        if (mactable.find({ grid.x - 1, grid.y, grid.z }) != mactable.end()) {
            if (mactable[{grid.x - 1, grid.y, grid.z}].getidentity() == 1) {
                avgx += mactable[{grid.x - 1, grid.y, grid.z}].getu().getx();
                numx++;
            }
        }
        if (mactable.find({ grid.x, grid.y - 1, grid.z }) != mactable.end()) {
            if (mactable[{grid.x, grid.y - 1, grid.z}].getidentity() == 1) {
                avgy += mactable[{grid.x, grid.y - 1, grid.z}].getu().gety();
                numy++;
            }
        }
        if (mactable.find({ grid.x, grid.y, grid.z - 1 }) != mactable.end()) {
            if (mactable[{grid.x, grid.y, grid.z - 1}].getidentity() == 1) {
                avgz += mactable[{grid.x, grid.y, grid.z - 1}].getu().getz();
                numz++;
            }
        }
        if (numx + numy + numz > 0) {
            double avg = avgx + avgy + avgz - (numx + numy + numz) * mactable[grid].getu().toarr()[index];
            return avg;
        }
    }
    return 0;
}

void calcpressure(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable) {
    int i = 0;
    double rho = 1;
    //typedef Matrix<double, Dynamic, Dynamic> MatrixXd;
    //set nums (ids) for everyone
    for (auto& grid : mactable) {
        mactable[grid.first].setnum(i);
        i++;
    }
    SparseMatrix<double> a(i, i);
    VectorXd p(i);
    VectorXd b(i);
    for (auto& grid : mactable) {
        int total = 0;
        int ki = 0;
        int tempnum = mactable[grid.first].getnum();
        if (mactable.find({ grid.first.x + 1, grid.first.y, grid.first.z }) != mactable.end()) {
            if (mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getidentity() < 2) {
                total--;
                if (mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getidentity() == 1) {
                    a.insert(tempnum, mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getnum()) = 1;
                }
                else {
                    ki++;
                }
            }
        }
        if (mactable.find({ grid.first.x, grid.first.y + 1, grid.first.z }) != mactable.end()) {
            if (mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getidentity() < 2) {
                total--;
                if (mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getidentity() == 1) {
                    a.insert(tempnum, mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getnum()) = 1;
                }
                else {
                    ki++;
                }
            }
        }
        if (mactable.find({ grid.first.x, grid.first.y, grid.first.z + 1 }) != mactable.end()) {
            if (mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getidentity() < 2) {
                total--;
                if (mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getidentity() == 1) {
                    a.insert(tempnum, mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getnum()) = 1;
                }
                else {
                    ki++;
                }
            }
        }
        if (mactable.find({ grid.first.x - 1, grid.first.y, grid.first.z }) != mactable.end()) {
            if (mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getidentity() < 2) {
                total--;
                if (mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getidentity() == 1) {
                    a.insert(tempnum, mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getnum()) = 1;
                }
                else {
                    ki++;
                }
            }
        }
        if (mactable.find({ grid.first.x, grid.first.y - 1, grid.first.z }) != mactable.end()) {
            if (mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getidentity() < 2) {
                total--;
                if (mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getidentity() == 1) {
                    a.insert(tempnum, mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getnum()) = 1;
                }
                else {
                    ki++;
                }
            }
        }
        if (mactable.find({ grid.first.x, grid.first.y, grid.first.z - 1 }) != mactable.end()) {
            if (mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getidentity() < 2) {
                total--;
                if (mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getidentity() == 1) {
                    a.insert(tempnum, mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getnum()) = 1;
                }
                else {
                    ki++;
                }
            }
        }
        a.insert(tempnum, tempnum) = total;
        double term = rho*h/dt;
        double term2 = ki * patm;
        b(tempnum) = term * divvectfield(mactable, grid.first) - term2;
    }
    //solve system of equations here
    ConjugateGradient<SparseMatrix<double>> cg;
    //BiCGSTAB<SparseMatrix<double> > solver;
    //solver.compute(a);
    //p = solver.solve(b);
    //p = solver.solve(b);
    cg.compute(a);
    p = cg.solve(b);
    //std::cout << "#iterations:     " << cg.iterations() << std::endl;
    //std::cout << "estimated error: " << cg.error() << std::endl;
    // update b, and solve again
    p = cg.solve(b);
    for (auto& grid : mactable) {
        mactable[grid.first].setp(p(mactable[grid.first].getnum()));
    }
}

double divvectfield(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, ThreeDInt grid) {
    double avgx = 0;
    double avgy = 0;
    double avgz = 0;
    if (mactable.find({ grid.x + 1, grid.y, grid.z }) != mactable.end()) {
        if (mactable[{grid.x + 1, grid.y, grid.z}].getidentity() < 2) {
            avgx += mactable[{grid.x + 1, grid.y, grid.z}].getu().getx();
        }
    }
    if (mactable.find({ grid.x, grid.y + 1, grid.z }) != mactable.end()) {
        if (mactable[{grid.x, grid.y + 1, grid.z}].getidentity() < 2) {
            avgy += mactable[{grid.x, grid.y + 1, grid.z}].getu().gety();
        }
    }
    if (mactable.find({ grid.x, grid.y, grid.z + 1 }) != mactable.end()) {
        if (mactable[{grid.x, grid.y, grid.z + 1}].getidentity() < 2) {
            avgz += mactable[{grid.x, grid.y, grid.z + 1}].getu().getz();
        }
    }
    return avgx - mactable[grid].getu().getx() + avgy - mactable[grid].getu().gety() + avgz - mactable[grid].getu().getz();
}

void applypressure(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable) {
    for (auto& grid : mactable) {
        double rho = 1;
        if (mactable[grid.first].getidentity() == 2 || mactable[grid.first].getidentity() == -1) {
            return;
        }
        double term = dt / (rho * h);
        Vect newu = mactable[grid.first].getu().sub(pressuregradient(mactable, grid.first).multiply(term));
        mactable[grid.first].setu(newu);
    }
}

Vect pressuregradient(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, ThreeDInt grid) {
    if (mactable[grid].getidentity() == 1) {
        double avgx = 0;
        double avgy = 0;
        double avgz = 0;
        if (mactable.find({ grid.x - 1, grid.y, grid.z }) != mactable.end()) {
            if (mactable[{grid.x - 1, grid.y, grid.z}].getidentity() == 1) {
                avgx += mactable[{grid.x - 1, grid.y, grid.z}].getp();
            }
            else if (mactable[{grid.x - 1, grid.y, grid.z}].getidentity() == 0) {
                avgx += 1;
            }
        }
        if (mactable.find({ grid.x, grid.y - 1, grid.z }) != mactable.end()) {
            if (mactable[{grid.x, grid.y - 1, grid.z}].getidentity() == 1) {
                avgy += mactable[{grid.x, grid.y - 1, grid.z}].getp();
            }
            else if (mactable[{grid.x, grid.y - 1, grid.z}].getidentity() == 0) {
                avgy += 1;
            }
        }
        if (mactable.find({ grid.x, grid.y, grid.z - 1 }) != mactable.end()) {
            if (mactable[{grid.x, grid.y, grid.z - 1}].getidentity() == 1) {
                avgz += mactable[{grid.x, grid.y, grid.z - 1}].getp();
            }
            else if (mactable[{grid.x, grid.y, grid.z - 1}].getidentity() == 1) {
                avgz += 1;
            }
        }
        return Vect(mactable[grid].getp()-avgx, mactable[grid].getp() - avgy, mactable[grid].getp() - avgz);
    }
    return Vect(); //might also be just the pressure?
}

void extrapolatefluidvelocities(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable) {
    for (auto& grid : mactable) {
        //set layer to 0 for fluid and -1 for non fluid
        if (grid.second.getidentity() == 1) {
            grid.second.setlayer(0);
        }
        else {
            grid.second.setlayer(-1);
        }
    }
    for (int i = 1; i < max(2.0, kcfl); i++) {
        for (auto& grid : mactable) {
            if (grid.second.getlayer() == -1) {
                int numx = 0;
                int numy = 0;
                int numz = 0;
                double avgx = 0;
                double avgy = 0;
                double avgz = 0;
                if (mactable.find({ grid.first.x + 1, grid.first.y, grid.first.z }) != mactable.end()) {
                    if (mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getlayer() == i - 1 && mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getidentity() != 1) {
                        avgx += mactable[{grid.first.x + 1, grid.first.y, grid.first.z}].getu().getx();
                        numx++;
                    }
                }
                if (mactable.find({ grid.first.x, grid.first.y + 1, grid.first.z }) != mactable.end()) {
                    if (mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getlayer() == i - 1 && mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getidentity() != 1) {
                        avgy += mactable[{grid.first.x, grid.first.y + 1, grid.first.z}].getu().gety();
                        numy++;
                    }
                }
                if (mactable.find({ grid.first.x, grid.first.y, grid.first.z + 1 }) != mactable.end()) {
                    if (mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getlayer() == i - 1 && mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getidentity() != 1) {
                        avgz += mactable[{grid.first.x, grid.first.y, grid.first.z + 1}].getu().getz();
                        numz++;
                    }
                }
                if (mactable.find({ grid.first.x - 1, grid.first.y, grid.first.z }) != mactable.end()) {
                    if (mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getlayer() == i - 1 && mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getidentity() != 1) {
                        avgx += mactable[{grid.first.x - 1, grid.first.y, grid.first.z}].getu().getx();
                        numx++;
                    }
                }
                if (mactable.find({ grid.first.x, grid.first.y - 1, grid.first.z }) != mactable.end()) {
                    if (mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getlayer() == i - 1 && mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getidentity() != 1) {
                        avgy += mactable[{grid.first.x, grid.first.y - 1, grid.first.z}].getu().gety();
                        numy++;
                    }
                }
                if (mactable.find({ grid.first.x, grid.first.y, grid.first.z - 1 }) != mactable.end()) {
                    if (mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getlayer() == i - 1 && mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getidentity() != 1) {
                        avgz += mactable[{grid.first.x, grid.first.y, grid.first.z - 1}].getu().getz();
                        numz++;
                    }
                }
                if (numx > 0) {
                    avgx = (double)numx / avgz;
                }
                else {
                    avgx = grid.second.getu().getx();
                }
                if (numy > 0) {
                    avgy = (double)numy / avgz;
                }
                else {
                    avgy = grid.second.getu().gety();
                }
                if (numz > 0) {
                    avgz = (double)numz / avgz;
                }
                else {
                    //avgz = grid.second.getu().getz();
                }
                grid.second.setu(Vect(avgx, avgy, avgz));
                grid.second.setlayer(i);
            }
        }
    }
}
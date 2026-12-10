#pragma once
#include "particle.h"
#include "gridcell.h"
#include <unordered_map>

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

void fluiddynamicsalgo(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, vector<Particle>& particles, double time);
void dynamicgridupdate(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, vector<Particle>& particles);
Punto traceparticle(double x, double y, double z, double t, unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable);
Vect getvelocity(double x, double y, double z, unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable);
double getinterpolatedval(double x, double y, double z, int index, unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable);
void applyviscosity(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable);
double scalarlaplacian(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, ThreeDInt grid, int index);
void calcpressure(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable);
double divvectfield(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, ThreeDInt grid);
void applypressure(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable);
Vect pressuregradient(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, ThreeDInt grid);
void applyexternalforces(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable, double time);
void extrapolatefluidvelocities(unordered_map<ThreeDInt, GridCell, ThreeDIntHash>& mactable);
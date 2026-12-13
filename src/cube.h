#pragma once

#include <vector>
#include <raylib.h>

#include "line.h"

struct Cube
{
	//Aristas de un escalon

	// X
	Line lineX1; /* Baja */
	Line lineX2; /* Baja */
	Line lineX3; /* Alta */
	Line lineX4; /* Alta */

	// Z
	Line lineZ1; /* Baja */
	Line lineZ2; /* Baja */
	Line lineZ3; /* Alta */
	Line lineZ4; /* Alta */

	// Y
	Line lineY1; /* Baja */
	Line lineY2; /* Baja */
	Line lineY3; /* Alta */
	Line lineY4; /* Alta */
};

Cube setCube(float sPosX, float sPosY, float sPosZ, float length, float height);

void setStair(std::vector <Cube>& cubes, Cube sCube, int repCount);

void calculateStairMeasures(std::vector <Cube>& cubes, float& perimeters, float& areas, float& volume);

void drawCube(Cube cube);
void drawStair(std::vector <Cube> cubes);
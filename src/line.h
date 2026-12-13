#pragma once

#include <raylib.h>

struct Line
{
	Vector3 sPos = { }; //Start position
	Vector3 ePos = { }; //End Position

	float length = 0.0f; //Largos

	Color color = WHITE;
};

void setLine(Line& line, Vector3 startPos, Vector3 endPos, float length);
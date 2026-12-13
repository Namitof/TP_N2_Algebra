#include "line.h"
#include <raylib.h>

void setLine(Line& line, Vector3 startPos, Vector3 endPos, float length)
{
	line.sPos = startPos;
	line.ePos = endPos;
	line.length = length;
}
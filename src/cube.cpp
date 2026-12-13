#include "cube.h"
#include "line.h"
#include <iostream>
#include <raylib.h>

Cube setCube(float sPosX, float sPosY, float sPosZ, float length, float height)
{
	Cube finalCube = {};

	// Posiciones de los vertices inferiores
	Vector3 bottom1 = { sPosX, sPosY, sPosZ };
	Vector3 bottom2 = { sPosX + length, sPosY, sPosZ };
	Vector3 bottom3 = { sPosX, sPosY, sPosZ + length };
	Vector3 bottom4 = { sPosX + length, sPosY, sPosZ + length };

	// Posiciones de los vertices superiores
	Vector3 top1 = { sPosX, sPosY + height, sPosZ };
	Vector3 top2 = { sPosX + length, sPosY + height, sPosZ };
	Vector3 top3 = { sPosX, sPosY + height, sPosZ + length };
	Vector3 top4 = { sPosX + length, sPosY + height, sPosZ + length };

	// Aristas inferiores
	setLine(finalCube.lineX1, bottom1, bottom2, length);
	setLine(finalCube.lineX2, bottom4, bottom3, length);

	setLine(finalCube.lineZ1, bottom1, bottom3, length);
	setLine(finalCube.lineZ2, bottom4, bottom2, length);

	// Aristas verticales
	setLine(finalCube.lineY1, bottom1, top1, height);
	setLine(finalCube.lineY2, bottom4, top4, height);
	setLine(finalCube.lineY3, bottom3, top3, height);
	setLine(finalCube.lineY4, bottom2, top2, height);

	// Aristas superiores
	setLine(finalCube.lineX3, top1, top2, length);
	setLine(finalCube.lineX4, top3, top4, length);

	setLine(finalCube.lineZ3, top1, top3, length);
	setLine(finalCube.lineZ4, top4, top2, length);

	return finalCube;
}


void setStair(std::vector <Cube>& cubes, Cube sCube, int repCount)
{
	int topValue = 0;

	//TODO: Comentarios no entiendo el if final de los for y la var topValue

	float lengthY = sCube.lineY1.length; //Alto magnitud vector C
	float lengthX = sCube.lineX1.length; //Largo magnitud vector A o B

	float finalLength = lengthX - (lengthY / 2);

	const float EPSILON = 0.0001f; //Tolerancia numerica para floats

	cubes.push_back(sCube);

	/* Gracias a esto me di cuenta que las longitudes de X y Z iniciales quedaban en la misma posicion que el primer cubo, por lo tanto encontre el problema en el setteo de esas posiciones y no en el length en si (Gracias Stef por recomendarme harcodear esto para entender el error)  */
	//newCube = setCube(cubes[0].lineY1.ePos.x + (lengthY / 4), cubes[0].lineY1.ePos.y, cubes[0].lineY1.sPos.z + (lengthY / 4), /*finalLength*/cubes[0].lineX1.length - (sCube.lineY1.length / 2), cubes[0].lineY1.length);

	for (int i = 0; i <= repCount; ++i)
	{
		if (i % 2 == 0)
		{
			// Setteo escalera de mayor a menor
			for (int j = topValue; lengthX - (lengthY * 2.0f) > EPSILON; ++j) //La condicion del for evita construir un cuboide con longitud cero o negativa.
			{
				// Distancia entre un punto de inicio de un cubo y otro
				float distanceStartingPos = lengthY;

				// Longitud final
				finalLength = lengthX - (lengthY * 2.0f);

				// Settea el cubo nuevo
				Cube newCube = setCube(cubes[j].lineY1.ePos.x + distanceStartingPos, cubes[j].lineY1.ePos.y, cubes[j].lineY1.sPos.z + distanceStartingPos, finalLength, cubes[j].lineY1.length);

				// Agrega el cubo nuevo al vector
				cubes.push_back(newCube);

				// Actualizamos la longitud para que el proximo escalon sea mas chico.
				lengthX -= (lengthY * 2.0f);

				// En caso de que el for se termine, toma ese valor como punto de inicio para el siguiente (se le suma 1 porque si no se queda con el anteultimo)
				if (lengthX - (lengthY * 2.0f) <= EPSILON)
					topValue = j + 1;
			}
		}
		else
		{
			// Setteo escalera de menor a mayor
			for (int k = topValue; lengthX + (lengthY * 2.0f) < sCube.lineX1.length + (lengthY * 2.0f) - EPSILON; ++k)
			{
				// Distancia entre un punto de inicio de un cubo y otro
				float distanceStartingPos = lengthY;

				// Longitud final
				finalLength = lengthX + (lengthY * 2.0f);

				// Settea el cubo nuevo
				Cube newCube = setCube(cubes[k].lineY1.ePos.x - distanceStartingPos, cubes[k].lineY1.ePos.y, cubes[k].lineY1.sPos.z - distanceStartingPos, finalLength, cubes[k].lineY1.length);

				// Agrega el cubo nuevo al vector
				cubes.push_back(newCube);

				// Actualizamos la longitud para que el proximo escalon sea mas grande.
				lengthX += (lengthY * 2.0f);

				// En caso de que el for se termine, toma ese valor como punto de inicio para el siguiente (se le suma 1 porque si no se queda con el anteultimo)
				if (lengthX + (lengthY * 2.0f) >= sCube.lineX1.length + (lengthY * 2.0f) - EPSILON)
					topValue = k + 1;
			}
		}
	}
}

void drawCube(Cube cube)
{
	DrawLine3D(cube.lineX1.sPos, cube.lineX1.ePos, YELLOW); /* A */
	DrawLine3D(cube.lineX2.sPos, cube.lineX2.ePos, RED); /* D */
	DrawLine3D(cube.lineX3.sPos, cube.lineX3.ePos, RED); /* I */
	DrawLine3D(cube.lineX4.sPos, cube.lineX4.ePos, RED); /* J */

	DrawLine3D(cube.lineZ1.sPos, cube.lineZ1.ePos, YELLOW); /* B */
	DrawLine3D(cube.lineZ2.sPos, cube.lineZ2.ePos, GREEN); /* E  */
	DrawLine3D(cube.lineZ3.sPos, cube.lineZ3.ePos, GREEN); /* K */
	DrawLine3D(cube.lineZ4.sPos, cube.lineZ4.ePos, GREEN); /* L */

	DrawLine3D(cube.lineY1.sPos, cube.lineY1.ePos, YELLOW); /* C */
	DrawLine3D(cube.lineY2.sPos, cube.lineY2.ePos, BROWN); /* F */
	DrawLine3D(cube.lineY3.sPos, cube.lineY3.ePos, WHITE); /* G */
	DrawLine3D(cube.lineY4.sPos, cube.lineY4.ePos, BLUE); /* H */
}

void drawStair(std::vector <Cube> cubes)
{
	for (int i = 0; i < cubes.size(); i++)
		drawCube(cubes[i]);
}

void calculateStairMeasures(std::vector <Cube>& cubes, float& perimeters, float& areas, float& volume)
{
	perimeters = 0.0f;
	areas = 0.0f;
	volume = 0.0f;

	const float EPSILON = 0.0001f; //Tolerancia para floats

	for (int i = 0; i < cubes.size(); i++)
	{
		float length = cubes[i].lineX1.length;
		float height = cubes[i].lineY1.length;

		//Perimetro -> Medida del contorno o borde exterior de una figura plana | Sumar todos los lados (o segmentos)
		//Area -> El area es la medida de la superficie | En rectangulos es base * altura
		//Volumen -> Es el espacio tridimensional que ocupa un cuerpo

		//Caras rectangulares (las caras laterales) -> Son 4 caras
		perimeters += 4.0f * (2.0f * (length + height)); 
		areas += 4.0f * (length * height);

		//Caras cuadradas (Cara superior e inferior) -> Son 2 caras
		perimeters += 2.0f * (4.0f * length);
		areas += 2.0f * (length * length);

		volume += length * length * height; //Largo x ancho x altura (en este caso largo y ancho son las magnitudes de B y A que son iguales)

		/*
		if (i == 0 || i == cubes.size() - 1)
		{
			perimeters += 4.0f * length;
			areas += length * length;
		}
		*/
	}
}
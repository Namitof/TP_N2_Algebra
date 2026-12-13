#include <string>
#include <cmath>
#include <ctime>

#include "cube.h"

enum SCREEN
{
	SETTING,
	DRAWING
};

enum ACTUAL_VALUE_SETTED
{
	MAGNITUDE,
	REPETITIONS
};

const int windowWidth = 1024;
const int windowHeight = 768;

const int maxCharsCount = 2;

Camera3D setCamera();

bool isTextCorrect(char text[]);

int getTextTranslated(char text[]);

void update(SCREEN& actualScreen, Rectangle textBox, bool& mouseOnText, int& letterCount, char text[], Camera3D& camera, int& N, Cube& sCube, std::vector <Cube>& cubes, int& repCount, ACTUAL_VALUE_SETTED& actualValueSetted, Vector3 vectorA, Vector3& vectorB, Vector3& vectorC, float& perimeters, float& areas, float& volume);
void draw(SCREEN actualScreen, Rectangle textBox, bool mouseOnText, int letterCount, char text[], Camera3D camera, std::vector <Cube> cubes, ACTUAL_VALUE_SETTED actualValueSetted, Vector3 vectorA, Vector3 vectorB, Vector3 vectorC, float perimeters, float areas, float volume);

Vector3 CrossProduct(Vector3 vectorA, Vector3 vectorB);

void CalculateAngleAndMagnitude(Vector3 currentVector, float& magnitude, Vector3& angles);

void CalculateVectorComponents(Vector3& currentVector, float magnitude, Vector3 angles);

void GenerateRandomVector(Vector3& currentVector);

void GenerateVectorB(Vector3 vectorA, Vector3& vectorB);

void GenerateVectorC(Vector3 vectorA, Vector3 vectorB, Vector3& vectorC, int N);

float GetMagnitude(Vector3 vector);

int main()
{
	SCREEN actualScreen = SETTING;
	ACTUAL_VALUE_SETTED actualValueSetted = MAGNITUDE;

	SetRandomSeed(time(NULL));

	InitWindow(windowWidth, windowHeight, "Algebra TP2");

	SetTargetFPS(60);

	char text[maxCharsCount + 1] = "\0";      // NOTE: One extra space required for null terminator char '\0'

	int letterCount = 0;
	int N = 0;
	int repCount = 0; //M

	Rectangle textBox = { windowWidth / 2.0f - 27.5f, windowHeight / 2.0f - 25, 55, 50 };

	Vector3 vectorA = {};
	Vector3 vectorB = {};
	Vector3 vectorC = {};

	float perimeters = 0.0f;	//Perimetros de las caras (sumo lados)
	float areas = 0.0f;			//Areas (base x altura)
	float volume = 0.0f;		//Volumen = area de la cara x profundidad

	GenerateRandomVector(vectorA);

	bool mouseOnText = false;

	Camera3D camera = setCamera();

	std::vector <Cube> cubes = {};

	Cube sCube = {};

	while (!WindowShouldClose())
	{
		update(actualScreen, textBox, mouseOnText, letterCount, text, camera, N, sCube, cubes, repCount, actualValueSetted, vectorA, vectorB, vectorC, perimeters, areas, volume);

		draw(actualScreen, textBox, mouseOnText, letterCount, text, camera, cubes, actualValueSetted, vectorA, vectorB, vectorC, perimeters, areas, volume);

		if (IsKeyPressed(KEY_Q))
		{
			camera.position = { sCube.lineZ1.sPos.x, sCube.lineZ1.sPos.y + 5, sCube.lineZ1.sPos.z };

			camera.target = { sCube.lineZ1.ePos.x, sCube.lineZ1.ePos.y, sCube.lineZ1.ePos.z };
		}
	}
}

Camera3D setCamera()
{
	Camera3D camera = Camera3D();

	camera.position = { 10.0f, 10.0f, 10.0f };
	camera.target = { 0.0f, 0.0f, 0.0f };
	camera.up = { 0.0f, 1.0f, 0.0f };
	camera.fovy = 90.0f;
	camera.projection = CAMERA_PERSPECTIVE;

	return camera;
}

bool isTextCorrect(char text[])
{
	return ((text[0] >= 49 && text[0] <= 57 && text[1] == '\0') || (text[0] == 49 && text[1] == 48));
}

int getTextTranslated(char text[])
{
	int finalValue = 0;

	switch (text[0])
	{
	case 49:

		if (text[1] == '0')
			finalValue = 10;
		else
			finalValue = 1;

		break;
	case 50:

		finalValue = 2;

		break;
	case 51:

		finalValue = 3;

		break;
	case 52:

		finalValue = 4;

		break;
	case 53:

		finalValue = 5;

		break;
	case 54:

		finalValue = 6;

		break;
	case 55:

		finalValue = 7;

		break;
	case 56:

		finalValue = 8;

		break;
	case 57:

		finalValue = 9;

		break;
	default:
		break;
	}

	return finalValue;
}

void update(SCREEN& actualScreen, Rectangle textBox, bool& mouseOnText, int& letterCount, char text[], Camera3D& camera, int& N, Cube& sCube, std::vector <Cube>& cubes, int& repCount, ACTUAL_VALUE_SETTED& actualValueSetted, Vector3 vectorA, Vector3& vectorB, Vector3& vectorC, float& perimeters, float& areas, float& volume)
{
	// Get char pressed (unicode character) on the queue
	int key = GetCharPressed();

	switch (actualScreen)
	{
	case SETTING:

		if (CheckCollisionPointRec(GetMousePosition(), textBox))
			mouseOnText = true;
		else
			mouseOnText = false;

		// Check if more characters have been pressed on the same frame
		while (key > 0)
		{
			if ((key >= 48) && (key <= 57) && (letterCount < maxCharsCount))
			{
				text[letterCount] = (char)key;
				text[letterCount + 1] = '\0'; // Add null terminator at the end of the string

				letterCount++;
			}

			key = GetCharPressed();  // Check next character in the queue
		}

		if (IsKeyPressed(KEY_BACKSPACE))
		{
			letterCount--;

			if (letterCount < 0)
				letterCount = 0;

			text[letterCount] = '\0';
		}

		if (IsKeyPressed(KEY_ENTER))
		{
			if (isTextCorrect(text))
			{
				if (N == 0)
				{
					N = getTextTranslated(text);

					GenerateVectorB(vectorA, vectorB);
					GenerateVectorC(vectorA, vectorB, vectorC, N);

					sCube = setCube(0, 0, 0, GetMagnitude(vectorA), GetMagnitude(vectorC));

					text[0] = NULL;
					text[1] = NULL;

					letterCount = 0;

					actualValueSetted = REPETITIONS;
				}
				else if (repCount == 0)
				{
					repCount = getTextTranslated(text);

					setStair(cubes, sCube, repCount);

					calculateStairMeasures(cubes, perimeters, areas, volume);

					float baseLength = sCube.lineX1.length;
					float totalHeight = cubes.back().lineY1.ePos.y;
					float distance = (baseLength > totalHeight ? baseLength : totalHeight) * 0.75f;

					camera.target = { baseLength / 2.0f, totalHeight / 2.0f, baseLength / 2.0f };
					camera.position = { camera.target.x + distance, camera.target.y + (distance / 2.0f), camera.target.z + distance };

					actualScreen = DRAWING;
				}
			}
		}

		break;
	case DRAWING:

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
			UpdateCamera(&camera, CAMERA_FREE);

		break;
	default:
		break;
	}
}

void draw(SCREEN actualScreen, Rectangle textBox, bool mouseOnText, int letterCount, char text[], Camera3D camera, std::vector <Cube> cubes, ACTUAL_VALUE_SETTED actualValueSetted, Vector3 vectorA, Vector3 vectorB, Vector3 vectorC, float perimeters, float areas, float volume)
{
	BeginDrawing();

	ClearBackground(BLACK);

	switch (actualScreen)
	{
	case SETTING:

		DrawRectangleRec(textBox, LIGHTGRAY);

		if (mouseOnText)
			DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, RED);
		else
			DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, DARKGRAY);

		DrawText(text, (int)textBox.x + 5, (int)textBox.y + 8, 40, MAROON);

		DrawText("Ingrese un valor entre 1 y 10", ((int)textBox.x + (int)textBox.width / 2) - (MeasureText("Ingrese un valor entre 1 y 10", 20) / 2), (int)textBox.y - (int)textBox.height, 20, DARKGRAY);

		switch (actualValueSetted)
		{
		case MAGNITUDE:

			DrawText("(N)", ((int)textBox.x + (int)textBox.width / 2) - (MeasureText("(N)", 20) / 2), (int)textBox.y - (int)textBox.height * 2, 20, RED);

			break;
		case REPETITIONS:

			DrawText("(M)", ((int)textBox.x + (int)textBox.width / 2) - (MeasureText("(M)", 20) / 2), (int)textBox.y - (int)textBox.height * 2, 20, RED);

			break;
		default:
			break;
		}

		if (letterCount < maxCharsCount)
			DrawText("_", (int)textBox.x + 8 + MeasureText(text, 40), (int)textBox.y + 12, 40, MAROON);

		break;
	case DRAWING:

		BeginMode3D(camera);

		drawStair(cubes);

		EndMode3D();

		DrawText(TextFormat("A = (%.2f, %.2f, %.2f)  |A| = %.2f", vectorA.x, vectorA.y, vectorA.z, GetMagnitude(vectorA)), 10, 10, 20, WHITE);
		DrawText(TextFormat("B = (%.2f, %.2f, %.2f)  |B| = %.2f", vectorB.x, vectorB.y, vectorB.z, GetMagnitude(vectorB)), 10, 35, 20, WHITE);
		DrawText(TextFormat("C = (%.2f, %.2f, %.2f)  |C| = %.2f", vectorC.x, vectorC.y, vectorC.z, GetMagnitude(vectorC)), 10, 60, 20, WHITE);

		DrawText(TextFormat("Sumatoria de perimetros de las caras: %.2f", perimeters), 10, 95, 20, YELLOW);
		DrawText(TextFormat("Sumatoria de areas de las caras: %.2f", areas), 10, 120, 20, YELLOW);
		DrawText(TextFormat("Volumen de la figura: %.2f", volume), 10, 145, 20, YELLOW);

		break;
	default:
		break;
	}

	EndDrawing();
}

void CalculateAngleAndMagnitude(Vector3 currentVector, float& magnitude, Vector3& angles)
{
	//Los grados estan en radianes
	magnitude = sqrt((currentVector.x * currentVector.x) + (currentVector.y * currentVector.y) + (currentVector.z * currentVector.z)); // Sacar magnitud
	angles.x = acos(currentVector.x / magnitude); // Arcocoseno
	angles.y = acos(currentVector.y / magnitude); // Arcocoseno
	angles.z = acos(currentVector.z / magnitude); // Arcocoseno
	//SOHCAHTOA

	// Convertir a grados
	// angles.x *= RAD2DEG;
	// angles.y *= RAD2DEG; 
	// angles.z *= RAD2DEG;

	//Radianes = Grados * (PI / 180 Grados);
	//Grados = Radianes * (180 Grados / PI);
}

void CalculateVectorComponents(Vector3& currentVector, float magnitude, Vector3 angles)
{
	//SOHCAHTOA
	currentVector.x = magnitude * cos(angles.x);
	currentVector.y = magnitude * cos(angles.y);
	currentVector.z = magnitude * cos(angles.z);

	//Cos(angles.x) = vector.x / |magnitud|
}

void GenerateRandomVector(Vector3& currentVector)
{
	const int MIN_MAGNITUDE = 1; //1
	const int MAX_MAGNITUDE = 50; //5

	const int MIN_ANGLE = 0;
	const int MAX_ANGLE = 360;

	const float DIVISION = 100.0f;

	float magnitude = 0.0f;

	float alpha = 0.0f; //X
	float beta = 0.0f;	//Y
	float gamma = 0.0f; //Z

	float randomNumber = 0;

	bool loopCondition;

	magnitude = GetRandomValue(MIN_MAGNITUDE * DIVISION, MAX_MAGNITUDE * DIVISION) / DIVISION;

	loopCondition = (cos(alpha) * cos(alpha)) + (cos(beta) * cos(beta)) > 1; // Debe cortarse el loop cuando cos(alpha)^2 + cos(beta)^2 <= 1 
	// (Porque sino cuando quiera sacar gamma me queda raiz de numero negativo)
	do
	{
		alpha = GetRandomValue(MIN_ANGLE * DIVISION, MAX_ANGLE * DIVISION) / DIVISION;
		beta = GetRandomValue(MIN_ANGLE * DIVISION, MAX_ANGLE * DIVISION) / DIVISION;

		//Convertir a radianes
		alpha *= DEG2RAD; // grados * (PI/ 180 grados)
		beta *= DEG2RAD;  // grados * (PI/ 180 grados)

		loopCondition = (cos(alpha) * cos(alpha)) + (cos(beta) * cos(beta)) > 1;

	} while (loopCondition);

	//Me quedo con la raiz positiva
	gamma = acos(sqrt(1 - (cos(alpha) * cos(alpha)) - (cos(beta) * cos(beta))));

	// Se debe cumplir que -> cos^2(alpha) + cos^2(beta) + cos^2(gama) = 1
	// https://aga.frba.utn.edu.ar/vectores-en-r3/
	// https://youtu.be/oWwgZmHdGfk

	//Todos los angulos estan en radianes

	//Angulos directores (angulo entre el vector y cada eje)

	Vector3 angles;
	angles.x = alpha;
	angles.y = beta;
	angles.z = gamma;

	CalculateVectorComponents(currentVector, magnitude, angles);
}

Vector3 CrossProduct(Vector3 vectorA, Vector3 vectorB)
{
	Vector3 result;
	result.x = (vectorA.y * vectorB.z) - (vectorA.z * vectorB.y);
	result.y = -((vectorA.x * vectorB.z) - (vectorA.z * vectorB.x));
	result.z = (vectorA.x * vectorB.y) - (vectorA.y * vectorB.x);

	return result;
}

void GenerateVectorB(Vector3 vectorA, Vector3& vectorB)
{
	// Crear un vector tridimensional (a partir de ahora, llamado vector B) que esté a 90º del vector A en sentido antihorario y con su misma magnitud.
	float magnitudeA = 0.0f;
	Vector3 anglesA;

	CalculateAngleAndMagnitude(vectorA, magnitudeA, anglesA);

	// Normalizo el vector a -> Vector unitario (de magnitud 1)
	Vector3 unitA;
	unitA.x = vectorA.x / magnitudeA;
	unitA.y = vectorA.y / magnitudeA;
	unitA.z = vectorA.z / magnitudeA;

	Vector3 reference = { 0.0f, 1.0f, 0.0f };

	// PARA EVITAR VECTORES PARALELOS (si hago producto cruz entre vectores paralelos me da un vector nulo)
	if (fabs(unitA.y) > 0.9999f)
		reference = { 1.0f, 0.0f, 0.0f };

	float directionMagnitude = 0.0f;
	Vector3 directionAngles;

	CalculateAngleAndMagnitude(CrossProduct(reference, unitA), directionMagnitude, directionAngles);

	CalculateVectorComponents(vectorB, magnitudeA, directionAngles);

	// El producto cruz entre dos vectores paralelos da un vector nulo (0,0,0)
	// Da cero -> Por el angulo: dos vectores paralelos forman un ángulo de 0° (mismo sentido) o 180° (sentidos opuestos). 
	// Como el modulo del producto vectorial es |A x B| = |A|.|B|.sen(anguloEntreEllos) y sen(0°) = sen(180°) = 0, el modulo es cero.
}

void GenerateVectorC(Vector3 vectorA, Vector3 vectorB, Vector3& vectorC, int N)
{
	float crossMagnitude = 0.0f;
	Vector3 crossAngles;

	CalculateAngleAndMagnitude(CrossProduct(vectorA, vectorB), crossMagnitude, crossAngles);

	CalculateVectorComponents(vectorC, (1.0f / N) * GetMagnitude(vectorA), crossAngles);
}

float GetMagnitude(Vector3 vector)
{
	//Teorema de pitagoras en 3 dimensiones
	//https://www.disfrutalasmatematicas.com/geometria/pitagoras-3d.html
	return sqrt((vector.x * vector.x) + (vector.y * vector.y) + (vector.z * vector.z));
}
#include "GameObjectVertical.h"

using namespace Azul;

GameObjectVertical::~GameObjectVertical()
{
}

GameObjectVertical::GameObjectVertical(GraphicsObject* poGraphicsObject) : GameObject(poGraphicsObject), delta_y(0.1f)
{
}

void GameObjectVertical::Update()
{
	delta_angle += 0.02f;

	Azul::Scale Scale(sx, sy, sz);
	Rot RotXYZ(Rot3::XYZ, xAngle * delta_angle, yAngle * delta_angle, zAngle * delta_angle);
	Trans TransA(x, y, z);

	y += delta_y;
	if (y > 7.50f) {
		delta_y *= -1.0f;
	}
	else if (y < -7.50f) {
		delta_y *= -1.0f;
	}

	*this->poWorld = Scale * RotXYZ * TransA;

	// PUSH to Graphics object
	this->poGraphicsObject->SetWorld(*this->poWorld);
}

#include "GameObjectBounce.h"

using namespace Azul;

GameObjectBounce::~GameObjectBounce()
{
}

GameObjectBounce::GameObjectBounce(GraphicsObject* poGraphicsObject) : GameObject(poGraphicsObject), delta_x(0.1f), delta_y(0.1f)
{
}

void GameObjectBounce::Update()
{
	delta_angle += 0.02f;

	Azul::Scale Scale(sx, sy, sz);
	Rot RotXYZ(Rot3::XYZ, xAngle * delta_angle, yAngle * delta_angle, zAngle * delta_angle);
	Trans TransA(x, y, z);

	x += delta_x;
	if (x > 10.0f) {
		delta_x *= -1.0f;
	}
	else if (x < -10.0f) {
		delta_x *= -1.0f;
	}

	y += delta_y;
	if (y > 7.5f) {
		delta_y *= -1.0f;
	}
	else if (y < -7.5f) {
		delta_y *= -1.0f;
	}

	*this->poWorld = Scale * RotXYZ * TransA;

	// PUSH to Graphics object
	this->poGraphicsObject->SetWorld(*this->poWorld);
}

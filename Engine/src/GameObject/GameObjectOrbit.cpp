#include "GameObjectOrbit.h"

using namespace Azul;

GameObjectOrbit::~GameObjectOrbit()
{

}

GameObjectOrbit::GameObjectOrbit(GraphicsObject* poGraphicsObject) : GameObject(poGraphicsObject), xOrbitOffset(0.0f), yOrbitOffset(0.0f), zOrbitOffset(0.0f)
{
}

void GameObjectOrbit::Update()
{
	delta_angle += 0.01f;

	Azul::Scale Scale(sx, sy, sz);
	Trans TransB(xOrbitOffset, yOrbitOffset, zOrbitOffset);
	Rot RotXYZ(Rot3::XYZ, xAngle * delta_angle, yAngle * delta_angle, zAngle * delta_angle);
	Trans TransA(x, y, z);

	*this->poWorld = Scale * TransB * RotXYZ * TransA;

	// PUSH to Graphics object
	this->poGraphicsObject->SetWorld(*this->poWorld);
}

void Azul::GameObjectOrbit::SetOrbitOffset(const float _xOrbitOffset, const float _yOrbitOffset, const float _zOrbitOffset)
{
	this->xOrbitOffset = _xOrbitOffset;
	this->yOrbitOffset = _yOrbitOffset;
	this->zOrbitOffset = _zOrbitOffset;
}



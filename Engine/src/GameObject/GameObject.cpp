//----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------

#include "MathEngine.h"
#include "GameObject.h"
#include "Game.h"

namespace Azul
{

GameObject::GameObject(GraphicsObject *pGraphicsObject)
		: poGraphicsObject(pGraphicsObject), delta_angle(0.0f)
{
	assert(pGraphicsObject);

	this->poWorld = new Mat4(Special::Identity);
	assert(this->poWorld);
}

GameObject::~GameObject()
{
	delete this->poGraphicsObject;
	delete this->poWorld;
}

Mat4 *GameObject::GetWorld()
{
	return this->poWorld;
}

float GameObject::GetRotationAngleDelta() const
{
	return delta_angle;
}

void GameObject::setRotationAngleDelta(const float angle)
{
	this->delta_angle = angle;
}

void GameObject::SetScale(const float _sx, const float _sy, const float _sz)
{
	this->sx = _sx;
	this->sy = _sy;
	this->sz = _sz;
}

void GameObject::SetRotate(const float _xAngle, const float _yAngle, const float _zAngle)
{
	this->xAngle = _xAngle;
	this->yAngle = _yAngle;
	this->zAngle = _zAngle;
}

void GameObject::SetTranslate(const float _x, const float _y, const float _z)
{
	this->x = _x;
	this->y = _y;
	this->z = _z;
}

void GameObject::SetOrbitOffset(const float _xOrbitOffset, const float _yOrbitOffset, const float _zOrbitOffset)
{
}

void GameObject::Update()
{
	delta_angle += 0.01f;

	Azul::Scale Scale(sx, sy, sz);
	Rot RotXYZ(Rot3::XYZ, xAngle * delta_angle, yAngle * delta_angle, zAngle * delta_angle);
	Trans TransA(x, y, z);

	*this->poWorld = Scale * RotXYZ * TransA;

	// PUSH to Graphics object
	this->poGraphicsObject->SetWorld(*this->poWorld);
}

void GameObject::SetWorld(Mat4 *world)
{
	assert(world);
	*this->poWorld = *world;
}

void GameObject::Draw()
{
	// ---------------------------------------------
	//  Transfer data to the constant buffer
	//    CPU ---> GPU
	//    World, View, Projection Matrix
	//    Set Shader
	//    Render
	// ---------------------------------------------
	this->poGraphicsObject->Render();

}

}

// --- End of File ---

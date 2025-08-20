#include "CameraUnder.h"

CameraUnder::~CameraUnder()
{
}

CameraUnder::CameraUnder(CameraUnder::Name _name, float _aspectRatio) : Camera(_name)
{
	this->aspectRatio = _aspectRatio;

	Vec3 camPos(0, -20, 0);
	Vec3 tarVect(0, 0, 0);
	Vec3 upVect(0, 0, -1);

	this->setOrientAndPosition(upVect, tarVect, camPos);
	this->setPerspective(50.0f, this->aspectRatio, 0.1f, 1000.0f);
}

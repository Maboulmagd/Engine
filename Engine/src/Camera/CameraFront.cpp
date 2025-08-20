#include "CameraFront.h"

CameraFront::~CameraFront()
{
}

CameraFront::CameraFront(CameraFront::Name _name, float _aspectRatio) : Camera(_name)
{
	this->aspectRatio = _aspectRatio;

	Vec3 camPos(0, 0, -20);
	Vec3 tarVect(0, 0, 0);
	Vec3 upVect(0, 1, 0);

	this->setOrientAndPosition(upVect, tarVect, camPos);
	this->setPerspective(50.0f, this->aspectRatio, 0.1f, 1000.0f);
}

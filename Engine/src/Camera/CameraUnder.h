#ifndef CAMERA_UNDER_H
#define CAMERA_UNDER_H

#include "Camera.h"

class CameraUnder : public Camera
{
public:

public:
	CameraUnder() = delete;
	CameraUnder(const CameraUnder&) = delete;
	CameraUnder& operator = (const CameraUnder&) = delete;
	virtual ~CameraUnder();

	CameraUnder(CameraUnder::Name _name, float _aspectRatio);


	// ---------------------------------------------
	// 	   Data:
	// ---------------------------------------------


};

#endif

// --- End of File ---

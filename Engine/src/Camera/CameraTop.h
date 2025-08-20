#ifndef CAMERA_TOP_H
#define CAMERA_TOP_H

#include "Camera.h"

class CameraTop : public Camera
{
public:

public:
	CameraTop() = delete;
	CameraTop(const CameraTop&) = delete;
	CameraTop& operator = (const CameraTop&) = delete;
	virtual ~CameraTop();

	CameraTop(CameraTop::Name _name, float _aspectRatio);


	// ---------------------------------------------
	// 	   Data:
	// ---------------------------------------------


};

#endif

// --- End of File ---

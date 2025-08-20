#ifndef CAMERA_BACK_H
#define CAMERA_BACK_H

#include "Camera.h"

class CameraBack : public Camera
{
public:

public:
	CameraBack() = delete;
	CameraBack(const CameraBack&) = delete;
	CameraBack& operator = (const CameraBack&) = delete;
	virtual ~CameraBack();

	CameraBack(CameraBack::Name _name, float _aspectRatio);


	// ---------------------------------------------
	// 	   Data:
	// ---------------------------------------------


};

#endif

// --- End of File ---

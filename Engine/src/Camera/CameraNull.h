#ifndef CAMERA_NULL_H
#define CAMERA_NULL_H

#include "Camera.h"

class CameraNull : public Camera
{
public:

public:
	CameraNull() = delete;
	CameraNull(const CameraNull&) = delete;
	CameraNull& operator = (const CameraNull&) = delete;
	virtual ~CameraNull();

	CameraNull(CameraNull::Name _name);


	// ---------------------------------------------
	// 	   Data:
	// ---------------------------------------------


};

#endif

// --- End of File ---

#ifndef CAMERA_FRONT_H
#define CAMERA_FRONT_H

#include "Camera.h"

class CameraFront : public Camera 
{
public:

public:
	CameraFront() = delete;
	CameraFront(const CameraFront&) = delete;
	CameraFront& operator = (const CameraFront&) = delete;
	virtual ~CameraFront();

	CameraFront(CameraFront::Name _name, float _aspectRatio);


	// ---------------------------------------------
	// 	   Data:
	// ---------------------------------------------


};

#endif

// --- End of File ---

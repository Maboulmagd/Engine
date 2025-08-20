#ifndef CAMERA_NODE_MAN_H
#define CAMERA_NODE_MAN_H 

#include "ManBase.h"
#include "CameraNode.h"
#include "Camera.h"

class CameraNodeMan : public ManBase
{
	//----------------------------------------------------------------------
	// Static Methods
	//----------------------------------------------------------------------
public:
	static void Create(int reserveNum = 0, int reserveGrow = 1);
	static void Destroy();

	static CameraNode* Add(Camera::Name name, Camera* pCamera);
	static CameraNode* Find(Camera::Name name);

	static void Remove(CameraNode* pNode);
	static void Dump();

	static void Update();

	static void SetCurrCamera(Camera* pCamera);
	static Camera* GetCurrCamera();

	//----------------------------------------------------------------------
	// Private methods
	//----------------------------------------------------------------------
private:
	static CameraNodeMan* privGetInstance();

	~CameraNodeMan();
	CameraNodeMan(int reserveNum, int reserveGrow);

	//----------------------------------------------------------------------
	// Override Abstract methods
	//----------------------------------------------------------------------
protected:
	DLink* derivedCreateNode() override;

	//----------------------------------------------------------------------
	// Data: unique data for this manager 
	//----------------------------------------------------------------------
private:
	CameraNode* poNodeCompare;
	Camera* pCurrCamera;
	static CameraNodeMan* posInstance;

};

#endif

// --- End of File ---

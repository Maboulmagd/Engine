#include "CameraNodeMan.h"
#include "CameraNull.h"
#include "ManBase.h"
#include "DLinkMan.h"

CameraNodeMan* CameraNodeMan::posInstance = nullptr;

Vec3 Orig_up;
Vec3 Orig_tar;
Vec3 Orig_pos;
Vec3 Orig_upNorm;
Vec3 Orig_forwardNorm;
Vec3 Orig_RightNorm;

Vec3 obj(0.0f, 0.0f, 0.0f);

//----------------------------------------------------------------------
// Constructor
//----------------------------------------------------------------------
CameraNodeMan::CameraNodeMan(int reserveNum, int reserveGrow)
	: ManBase(new DLinkMan(), new DLinkMan(), reserveNum, reserveGrow)
{
	// Preload the reserve
	this->proFillReservedPool(reserveNum);

	// initialize derived data here
	Camera* pCamera = new CameraNull(Camera::Name::CameraNull);
	assert(pCamera);

	this->poNodeCompare = new CameraNode();
	assert(this->poNodeCompare);

	this->poNodeCompare->Set(Camera::Name::CameraNull, pCamera);
}

CameraNodeMan::~CameraNodeMan()
{
	delete this->poNodeCompare;
	this->poNodeCompare = nullptr;

	// iterate through the list and delete
	Iterator* pIt = this->baseGetActiveIterator();

	DLink* pNode = pIt->First();

	// Walk through the nodes
	while (!pIt->IsDone())
	{
		CameraNode* pDeleteMe = (CameraNode*)pIt->Curr();
		pNode = pIt->Next();
		delete pDeleteMe;
	}

	pIt = this->baseGetReserveIterator();

	pNode = pIt->First();

	// Walk through the nodes
	while (!pIt->IsDone())
	{
		CameraNode* pDeleteMe = (CameraNode*)pIt->Curr();
		pNode = pIt->Next();
		delete pDeleteMe;
	}
}

//----------------------------------------------------------------------
// Static Methods
//----------------------------------------------------------------------
void CameraNodeMan::Create(int reserveNum, int reserveGrow)
{
	// make sure values are ressonable 
	assert(reserveNum >= 0);
	assert(reserveGrow > 0);

	// initialize the singleton here
	assert(posInstance == nullptr);

	// Do the initialization
	if (posInstance == nullptr)
	{
		posInstance = new CameraNodeMan(reserveNum, reserveGrow);
	}
}

void CameraNodeMan::Destroy()
{
	CameraNodeMan* pMan = CameraNodeMan::privGetInstance();
	assert(pMan != nullptr);
	AZUL_UNUSED_VAR(pMan);

	delete CameraNodeMan::posInstance;
	CameraNodeMan::posInstance = nullptr;
}

CameraNode* CameraNodeMan::Add(Camera::Name name, Camera* pCamera)
{
	assert(pCamera);

	CameraNodeMan* pMan = CameraNodeMan::privGetInstance();
	assert(pMan);

	CameraNode* pNode = (CameraNode*)pMan->baseAddToFront();
	assert(pNode != nullptr);

	// Initialize the date
	pNode->Set(name, pCamera);

	return pNode;
}

CameraNode* CameraNodeMan::Find(Camera::Name _name)
{
	CameraNodeMan* pMan = CameraNodeMan::privGetInstance();
	assert(pMan != nullptr);

	// Compare functions only compares two Nodes

	// So:  Use the Compare Node - as a reference
	//      use in the Compare() function
	Camera* pCamera = pMan->poNodeCompare->GetCamera();
	assert(pCamera);

	pCamera->name = _name;

	CameraNode* pData = (CameraNode*)pMan->baseFind(pMan->poNodeCompare);
	return pData;
}

void CameraNodeMan::Remove(CameraNode* pNode)
{
	assert(pNode != nullptr);

	CameraNodeMan* pMan = CameraNodeMan::privGetInstance();
	assert(pMan != nullptr);

	pMan->baseRemove(pNode);
}

void CameraNodeMan::Dump()
{
	CameraNodeMan* pMan = CameraNodeMan::privGetInstance();
	assert(pMan != nullptr);

	pMan->baseDump();
}

void CameraNodeMan::Update()
{
	if ((GetKeyState('F') & 0x8000))
	{
		// Reset current camera so that when we switch back to it, it is in default (starting position)
		obj.set(0, 0, 0);
		posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);

		// Switch to front camera (default camera)
		CameraNode* pCameraNode = posInstance->Find(Camera::Name::CameraFront);
		assert(pCameraNode);
		Camera* pCamera = pCameraNode->GetCamera();
		assert(pCamera);

		posInstance->SetCurrCamera(pCamera);

		// Reset
		//obj.set(0, 0, 0);
		//posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);
	}

	if ((GetKeyState('T') & 0x8000))
	{
		// Reset current camera so that when we switch back to it, it is in default (starting position)
		obj.set(0, 0, 0);
		posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);

		// Switch to top camera (birds eye view)
		CameraNode* pCameraNode = posInstance->Find(Camera::Name::CameraTop);
		assert(pCameraNode);
		Camera* pCamera = pCameraNode->GetCamera();
		assert(pCamera);

		posInstance->SetCurrCamera(pCamera);

		// Reset
		//obj.set(0, 0, 0);
		//posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);
	}

	if ((GetKeyState('U') & 0x8000))
	{
		// Reset current camera so that when we switch back to it, it is in default (starting position)
		obj.set(0, 0, 0);
		posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);

		// Switch to top camera (birds eye view)
		CameraNode* pCameraNode = posInstance->Find(Camera::Name::CameraUnder);
		assert(pCameraNode);
		Camera* pCamera = pCameraNode->GetCamera();
		assert(pCamera);

		posInstance->SetCurrCamera(pCamera);

		// Reset
		//obj.set(0, 0, 0);
		//posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);
	}

	if ((GetKeyState('B') & 0x8000))
	{
		// Reset current camera so that when we switch back to it, it is in default (starting position)
		obj.set(0, 0, 0);
		posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);

		// Switch to top camera (birds eye view)
		CameraNode* pCameraNode = posInstance->Find(Camera::Name::CameraBack);
		assert(pCameraNode);
		Camera* pCamera = pCameraNode->GetCamera();
		assert(pCamera);

		posInstance->SetCurrCamera(pCamera);

		// Reset
		//obj.set(0, 0, 0);
		//posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);
	}

	if ((GetKeyState('S') & 0x8000))
	{
		// Reset whatever current camera we're updating
		obj.set(0, 0, 0);
		posInstance->pCurrCamera->SetHelper(Orig_up, Orig_tar, Orig_pos);
	}

	if ((GetKeyState('W') & 0x8000))
	{
		Vec3 newObj(2, 0, 0);
		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm

		Vec3 delta = newObj - obj;

		up += delta;
		tar += delta;
		pos += delta;

		obj = newObj;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	if ((GetKeyState('E') & 0x8000))
	{
		Vec3 newObj(-2, 0, 0);
		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm

		Vec3 delta = newObj - obj;

		up += delta;
		tar += delta;
		pos += delta;

		obj = newObj;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	if ((GetKeyState('D') & 0x8000))
	{

		Vec3 newObj(0, 0, 0);
		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm
		Vec3 delta = newObj - obj;

		up += delta;
		tar += delta;
		pos += delta;

		obj = newObj;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	if ((GetKeyState('I') & 0x8000))
	{
		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm
		//	tar = obj;

		pos = pos + 0.10f * forwardNorm;
		//tar = tar + 0.03f * forwardNorm;
		up = up + 0.10f * forwardNorm;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	if ((GetKeyState('O') & 0x8000))
	{
		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm
		//tar = obj;

		pos = pos - 0.10f * forwardNorm;
		up = up - 0.10f * forwardNorm;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);

	}

	if ((GetKeyState(VK_RIGHT) & 0x8000))
	{

		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm
		//	tar = obj;

		Trans TransA(tar);
		Trans NegTrans(-tar);

		Rot RotA;
		RotA.set(Axis::AxisAngle, upNorm, +0.03f);

		Mat4 M = NegTrans * RotA * TransA;

		up = Vec4(up, 1) * M;
		pos = Vec4(pos, 1) * M;
		tar = Vec4(tar, 1) * M;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	if ((GetKeyState(VK_LEFT) & 0x8000))
	{

		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm
		//	tar = obj;

		Trans TransA(tar);
		Trans NegTrans(-tar);

		Rot RotA;
		RotA.set(Axis::AxisAngle, upNorm, -0.03f);

		Mat4 M = NegTrans * RotA * TransA;

		up = Vec4(up, 1) * M;
		pos = Vec4(pos, 1) * M;
		tar = Vec4(tar, 1) * M;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	if ((GetKeyState(VK_DOWN) & 0x8000))
	{
		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		//	tar = obj;

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm

		Trans TransA(tar);
		Trans NegTrans(-tar);
		Rot RotA;
		RotA.set(Axis::AxisAngle, rightNorm, 0.03f);

		Mat4 M = NegTrans * RotA * TransA;

		up = Vec4(up, 1) * M;
		pos = Vec4(pos, 1) * M;
		tar = Vec4(tar, 1) * M;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	if ((GetKeyState(VK_UP) & 0x8000))
	{
		Vec3 pos;
		Vec3 tar;
		Vec3 up;
		Vec3 upNorm;
		Vec3 forwardNorm;
		Vec3 rightNorm;

		posInstance->pCurrCamera->GetHelper(up, tar, pos, upNorm, forwardNorm, rightNorm);

		// OK, now 3 points... pos, tar, up
		//     now 3 normals... upNorm, forwardNorm, rightNorm
		//tar = obj;

		Trans TransA(tar);
		Trans NegTrans(-tar);
		Rot RotA;
		RotA.set(Axis::AxisAngle, rightNorm, -0.03f);

		Mat4 M = NegTrans * RotA * TransA;

		up = Vec4(up, 1) * M;
		pos = Vec4(pos, 1) * M;
		tar = Vec4(tar, 1) * M;

		posInstance->pCurrCamera->SetHelper(up, tar, pos);
	}

	posInstance->pCurrCamera->updateCamera();
}

void CameraNodeMan::SetCurrCamera(Camera* pCamera)
{
	assert(pCamera);
	posInstance->pCurrCamera = pCamera;
	
	// squirrel for reset
	posInstance->pCurrCamera->updateCamera();
	posInstance->pCurrCamera->GetHelper(Orig_up, Orig_tar, Orig_pos, Orig_upNorm, Orig_forwardNorm, Orig_RightNorm);
}

Camera* CameraNodeMan::GetCurrCamera()
{
	return posInstance->pCurrCamera;
}

//----------------------------------------------------------------------
// Private methods
//----------------------------------------------------------------------
CameraNodeMan* CameraNodeMan::privGetInstance()
{
	// Safety - this forces users to call Create() first before using class
	assert(posInstance != nullptr);

	return posInstance;
}

//----------------------------------------------------------------------
// Override Abstract methods
//----------------------------------------------------------------------
DLink* CameraNodeMan::derivedCreateNode()
{
	DLink* pNodeBase = new CameraNode();
	assert(pNodeBase != nullptr);

	return pNodeBase;
}


// --- End of File ---





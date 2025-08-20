#include "MeshNodeMan.h"
#include "MeshNull.h"
#include "ManBase.h"
#include "DLinkMan.h"

MeshNodeMan* MeshNodeMan::posInstance = nullptr;

MeshNodeMan::MeshNodeMan(int reserveNum, int reserveGrow)
	: ManBase(new DLinkMan(), new DLinkMan(), reserveNum, reserveGrow)
{
	// Preload the reserve
	this->proFillReservedPool(reserveNum);

	// -----------------------
	// Compare Node create
	// -----------------------
	Mesh* pMesh = new MeshNull();
	assert(pMesh);
	this->poNodeCompare = new MeshNode();
	assert(this->poNodeCompare);
	this->poNodeCompare->Set(Mesh::Name::NULL_MESH, pMesh);
}

MeshNodeMan::~MeshNodeMan()
{
	delete this->poNodeCompare;
	this->poNodeCompare = nullptr;

	// Iterate through the list and delete
	Iterator* pIterator = this->baseGetActiveIterator();

	DLink* pNode = pIterator->First();

	// Walk through the nodes
	while (!pIterator->IsDone()) {
		MeshNode* pDeleteMe = (MeshNode*)pIterator->Curr();
		pNode = pIterator->Next();
		delete pDeleteMe;
	}

	pIterator = this->baseGetReserveIterator();

	pNode = pIterator->First();

	// Walk through the nodes
	while (!pIterator->IsDone()) {
		MeshNode* pDeleteMe = (MeshNode*)pIterator->Curr();
		pNode = pIterator->Next();
		delete pDeleteMe;
	}
}

//----------------------------------------------------------------------
// Static Methods
//----------------------------------------------------------------------
void MeshNodeMan::Create(int reserveNum, int reserveGrow)
{
	// Make sure the values are reasonable
	assert(reserveNum >= 0);
	assert(reserveGrow > 0);

	// Initialize the singleton here
	assert(posInstance == nullptr);

	// Do the initialization
	if (posInstance == nullptr) {
		posInstance = new MeshNodeMan(reserveNum, reserveGrow);
	}
}

void MeshNodeMan::Destroy()
{
	MeshNodeMan* pMan = MeshNodeMan::privGetInstance();
	assert(pMan != nullptr);
	AZUL_UNUSED_VAR(pMan);

	delete MeshNodeMan::posInstance;
	MeshNodeMan::posInstance = nullptr;
}

MeshNode* MeshNodeMan::Add(Mesh::Name name, Mesh* pMesh)
{
	MeshNodeMan* pMan = MeshNodeMan::privGetInstance();
	assert(pMan != nullptr);

	MeshNode* pNode = (MeshNode*)pMan->baseAddToFront();
	assert(pNode != nullptr);

	// Initialize the data
	pNode->Set(name, pMesh);

	return pNode;
}

MeshNode* MeshNodeMan::Find(Mesh::Name _name)
{
	MeshNodeMan* pMan = MeshNodeMan::privGetInstance();
	assert(pMan != nullptr);


	// Compare functions only compares two nodes

	// So: Use the Compare node - as a reference
	//	   use in the Compare() function
	Mesh* pMesh = pMan->poNodeCompare->GetMesh();
	assert(pMesh);

	pMesh->name = _name;

	MeshNode* pData = (MeshNode*)pMan->baseFind(pMan->poNodeCompare);
	return pData;
}

void MeshNodeMan::Remove(MeshNode* pNode)
{
	assert(pNode != nullptr);

	MeshNodeMan* pMan = MeshNodeMan::privGetInstance();
	assert(pMan != nullptr);

	pMan->baseRemove(pNode);
}

void MeshNodeMan::Dump()
{
	MeshNodeMan* pMan = MeshNodeMan::privGetInstance();
	assert(pMan != nullptr);

	pMan->baseDump();
}

//----------------------------------------------------------------------
// Private methods
//----------------------------------------------------------------------
MeshNodeMan* MeshNodeMan::privGetInstance()
{
	// Safety - this forces users to call Create() first before using class
	assert(posInstance != nullptr);
	return posInstance;
}

//----------------------------------------------------------------------
// Override Abstract methods
//----------------------------------------------------------------------
DLink* MeshNodeMan::derivedCreateNode()
{
	DLink* pNodeBase = new MeshNode();
	assert(pNodeBase != nullptr);

	return pNodeBase;
}

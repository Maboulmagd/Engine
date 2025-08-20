#include "MeshNode.h"
#include "StringThis.h"

MeshNode::MeshNode() : DLink(), poMesh(nullptr)
{
	this->privClear();
}

MeshNode::~MeshNode()
{
	this->privClear();
}

void MeshNode::Set(Mesh::Name name, Mesh* pMesh)
{
	assert(pMesh != nullptr);
	this->poMesh = pMesh;

	this->poMesh->SetName(name);
}

Mesh* MeshNode::GetMesh()
{
	return this->poMesh;
}

char* MeshNode::GetName()
{
	char* pName = nullptr;
	if (this->poMesh)
	{
		pName = this->poMesh->GetName();
	}

	return pName;
}

void MeshNode::Wash()
{
	this->privClear();
}

bool MeshNode::Compare(DLink* pTargetNode)
{
	// This is used in ManBase.Find() 
	assert(pTargetNode);

	MeshNode* pDataB = (MeshNode*)pTargetNode;

	bool status = false;

	assert(pDataB->poMesh);
	assert(this->poMesh);

	if (this->poMesh->name == pDataB->poMesh->name)
	{
		status = true;
	}

	return status;
}

void MeshNode::Dump()
{
	Trace::out("      MeshNode(%p)\n", this);

	// Data:
	if (this->poMesh)
	{
		Trace::out("      Mesh(%p) \n", this->poMesh);
		Trace::out("      Name: %s \n", StringMe(this->poMesh->name));
	}
	else
	{
		Trace::out("      Name: %s \n", "null");
	}

	DLink::Dump();
}

void MeshNode::privClear()
{
	if (this->poMesh != nullptr)
	{
		delete this->poMesh;
	}
	this->poMesh = nullptr;
}

//----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------

#include "Engine.h"
#include "Mesh.h"
#include "StringThis.h"
#include "DirectXDeviceMan.h"
#include "ShaderMappings.h"

using namespace Azul;

Mesh::Mesh(unsigned int _numVerts, unsigned int _numIndices)
	:
	numVerts{_numVerts},
	numIndices{_numIndices}
{
}

Mesh::~Mesh()
{
}

void Mesh::Wash()
{
}

bool Mesh::Compare(DLink* pTarget)
{
	// This is used in ManBase.Find() 
	assert(pTarget != nullptr);

	Mesh* pDataB = (Mesh*)pTarget;

	bool status = false;

	if (this->name == pDataB->name)
	{
		status = true;
	}

	return status;
}

char* Mesh::GetName()
{
	// todo - Hack understand why is this needed for print and fix...
	static char pTmp[128];
	strcpy_s(pTmp, 128, StringMe(this->name));
	return pTmp;
}

void Mesh::SetName(Mesh::Name _name)
{
	this->name = _name;
}

// --- End of File ---

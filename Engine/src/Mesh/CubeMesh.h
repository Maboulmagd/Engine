//----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------

#ifndef CUBE_MESH_H
#define CUBE_MESH_H

#include "Mesh.h"
#include "BufferIBV.h"
#include "BufferVBV.h"

class CubeMesh : public Mesh
{
public:
	CubeMesh();
	CubeMesh(const CubeMesh&) = delete;
	CubeMesh&operator = (CubeMesh&) = delete;
	virtual ~CubeMesh();

	virtual void ActivateMesh() override;
	virtual void RenderIndexBuffer() override;

	// Data
	BufferVBV VBVBuffer_pos;
	BufferVBV VBVBuffer_color;
	BufferVBV VBVBuffer_tex;
	BufferVBV VBVBuffer_norm;

	BufferIBV IBVBuffer;
};

#endif

// --- End of File ---

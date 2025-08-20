#ifndef CROSS_MESH_H
#define CROSS_MESH_H

#include "Mesh.h"
#include "BufferIBV.h"
#include "BufferVBV.h"

class CrossMesh : public Mesh
{
public:
	CrossMesh();
	CrossMesh(const CrossMesh&) = delete;
	CrossMesh& operator = (CrossMesh&) = delete;
	virtual ~CrossMesh();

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

#ifndef DIAMOND_MESH_H
#define DIAMOND_MESH_H

#include "Mesh.h"
#include "BufferIBV.h"
#include "BufferVBV.h"

class DiamondMesh : public Mesh {
public:
	DiamondMesh();
	DiamondMesh(const DiamondMesh&) = delete;
	DiamondMesh& operator = (DiamondMesh&) = delete;
	virtual ~DiamondMesh();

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


#ifndef PYRAMID_MESH_H
#define PYRAMID_MESH_H

#include "Mesh.h"
#include "BufferIBV.h"
#include "BufferVBV.h"

class PyramidMesh : public Mesh {
public:
	PyramidMesh();
	PyramidMesh(const PyramidMesh&) = delete;
	PyramidMesh& operator = (PyramidMesh&) = delete;
	virtual ~PyramidMesh();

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


#include "PyramidMesh.h"
#include "MathEngine.h"
#include "DirectXDeviceMan.h"
#include "ShaderMappings.h"

using namespace Azul;

uint32_t g_PyramidIndices[] =
{
	// Triangle indices... 
	// 6 triangles, 6 * 3 verts/tri = 18 indices
	//0, 1, 2,
	//3, 4, 5,
	//6, 7, 8,
	//9, 10, 11,
	//12, 13, 14,
	//15, 16, 17,

	1,0,2,
	4,3,5,
	7,6,8,
	10,9,11,
	13,12,14,
	16,15,17
};

VertexPos g_PyramidVertices_pos[] =
{
	// Triangle 0 (front face top from top view)
	Vec3(1.0f, 0.0f, 1.0f),
	Vec3(0.0f, 2.0f, 0.0f),
	Vec3(-1.0f, 0.0f, 1.0f),

	// Triangle 1 (right face top from top view)
	Vec3(1.0f, 0.0f, -1.0f),
	Vec3(0.0f, 2.0f, 0.0f),
	Vec3(1.0f, 0.0f, 1.0f),

	// Triangle 2 (back face top from top view)
	Vec3(-1.0f, 0.0f, -1.0f),
	Vec3(0.0f, 2.0f, 0.0f),
	Vec3(1.0f, 0.0f, -1.0f),

	// Triangle 3 (left face top from top view)
	Vec3(-1.0f, 0.0f, 1.0f),
	Vec3(0.0f, 2.0f, 0.0f),
	Vec3(-1.0f, 0.0f, -1.0f),

	// Triangle 4 (left base from top view) -> go CW
	Vec3(1.0f, 0.0f, 1.0f),
	Vec3(-1.0f, 0.0f, 1.0f),
	Vec3(-1.0f, 0.0f, -1.0f),

	// Triangle 5 (right base from top view) -> go CW
	Vec3(1.0f, 0.0f, 1.0f),
	Vec3(-1.0f, 0.0f, -1.0f),
	Vec3(1.0f, 0.0f, -1.0f),
};

VertexTexCoord g_PyramidVertices_texCoord[] =
{
	// Triangle 0
	Vec2f(0.0f, 0.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),

	// Triangle 1
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 2
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 3
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 4
	Vec2f(1.0f, 1.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 5
	Vec2f(0.0f, 1.0f),
	Vec2f(0.0f, 0.0f),
	Vec2f(1.0f, 0.0f),
};

VertexNorm g_PyramidVertices_norm[] =
{
	// Triangle 0
	Vec3f(-0.6f,  0.6f, -0.6f),
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(0.6f,  -0.6f, -0.6f),

	// Triangle 1
	Vec3f(0.6f, -0.6f, -0.6f),
	Vec3f(0.6f,  0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f, -0.6f),

	// Triangle 2
	Vec3f(0.6f, -0.6f, -0.6f),
	Vec3f(0.6f, -0.6f,  0.6f),
	Vec3f(0.6f,  0.6f, -0.6f),

	// Triangle 3
	Vec3f(0.6f, -0.6f,  0.6f),
	Vec3f(0.6f,  0.6f,  0.6f),
	Vec3f(0.6f,  0.6f, -0.6f),

	// Triangle 4
	Vec3f(0.6f, -0.6f, 0.6f),
	Vec3f(-0.6f, -0.6f, 0.6f),
	Vec3f(0.6f,  0.6f, 0.6f),

	// Triangle 5
	Vec3f(-0.6f, -0.6f, 0.6f),
	Vec3f(-0.6f,  0.6f, 0.6f),
	Vec3f(0.6f,  0.6f, 0.6f),
};

VertexColor g_PyramidVertices_color[] =
{
	 Vec3(0.8f, 0.65f, 0.0f),
	 Vec3(1.0f, 0.66f, 1.0f),
	 Vec3(0.4f, 0.6f, 0.8f),
	 Vec3(0.74f, 0.5f, 0.6f),
	 Vec3(0.65f, 0.34f, 0.74f),
	 Vec3(0.65f, 0.2f, 0.25f),
	 Vec3(0.2f, 0.25f, 0.65f),
	 Vec3(0.4f, 0.9f, 0.8f),
	 Vec3(0.9f, 0.8f, 0.4f),
	 Vec3(0.25f, 0.29f, 0.76f),
	 Vec3(0.75f, 0.55f, 0.34f),
	 Vec3(0.01f, 0.5f, 0.9f),
	 Vec3(1.0f, 0.5f, 0.25f),
	 Vec3(0.1f, 0.5f, 0.9f),
	 Vec3(0.91f, 0.92f, 0.93f),
	 Vec3(0.85f, 0.45f, 0.15f),
	 Vec3(1.0f, 0.2f, 0.1f),
	 Vec3(0.5f, 0.4f, 0.3f),
};

unsigned int NumPyramidVerts = sizeof(g_PyramidVertices_pos) / sizeof(g_PyramidVertices_pos[0]);
unsigned int NumPyramidIndices = sizeof(g_PyramidIndices) / sizeof(g_PyramidIndices[0]);


PyramidMesh::PyramidMesh()
	: Mesh(NumPyramidVerts, NumPyramidIndices),
	VBVBuffer_pos(sizeof(g_PyramidVertices_pos), sizeof(VertexPos), g_PyramidVertices_pos),
	VBVBuffer_color(sizeof(g_PyramidVertices_color), sizeof(VertexColor), g_PyramidVertices_color),
	VBVBuffer_tex(sizeof(g_PyramidVertices_texCoord), sizeof(VertexTexCoord), g_PyramidVertices_texCoord),
	VBVBuffer_norm(sizeof(g_PyramidVertices_norm), sizeof(VertexNorm), g_PyramidVertices_norm),
	IBVBuffer(sizeof(g_PyramidIndices), g_PyramidIndices)
{
}

PyramidMesh::~PyramidMesh()
{
}

void PyramidMesh::ActivateMesh()
{
	// ---------------------------------------------
	//    Set (point to ) vertex: position 
	//    Set (point to ) vertex: color
	//    Set (point to ) vertex: texCoord
	//    Set (point to ) vertex: norm
	// ---------------------------------------------
	this->VBVBuffer_pos.SetActive(VertexSlot::Position);
	this->VBVBuffer_color.SetActive(VertexSlot::Color);
	this->VBVBuffer_tex.SetActive(VertexSlot::TexCoord);
	this->VBVBuffer_norm.SetActive(VertexSlot::Norm);
}

void PyramidMesh::RenderIndexBuffer()
{
	// ---------------------------------------------
	//    Set (point to ) Index buffer 
	//    Render configuration: Triangles
	// ---------------------------------------------
	this->IBVBuffer.SetActive();
	DirectXDeviceMan::GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//--------------------------------------------------------
	// RENDER - using index data
	//--------------------------------------------------------
	DirectXDeviceMan::GetContext()->DrawIndexed(numIndices, 0, 0);
}


// --- End of File ---

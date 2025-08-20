//----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------

#include "CubeMesh.h"
#include "MathEngine.h"
#include "DirectXDeviceMan.h"
#include "ShaderMappings.h"

using namespace Azul;

uint32_t g_CubeIndices[] =
{
	1,0,2,
	4,3,5,
	7,6,8,
	10,9,11,
	13,12,14,
	16,15,17,
	19,18,20,
	22,21,23,
	25,24,26,
	28,27,29,
	31,30,32,
	34,33,35
};

VertexPos g_CubeVertices_pos[] =
{
	// Triangle 0 (back face left triangle from top view)
	Vec3(-1.0f,  1.0f, -1.0f),
	Vec3(-1.0f, -1.0f, -1.0f),
	Vec3(1.0f, -1.0f,  -1.0f),

	// Triangle 1 (back face right triangle from top view)
	Vec3(1.0f,  -1.0f, -1.0f),
	Vec3(1.0f,   1.0f, -1.0f),
	Vec3(-1.0f,  1.0f, -1.0f),

	// Triangle 2 (right face right triangle from top view)
	Vec3(1.0f, -1.0f, -1.0f),
	Vec3(1.0f, -1.0f,  1.0f),
	Vec3(1.0f,  1.0f, -1.0f),

	// Triangle 3 (right face left triangle from top view)
	Vec3(1.0f, -1.0f,  1.0f),
	Vec3(1.0f,  1.0f,  1.0f),
	Vec3(1.0f,  1.0f, -1.0f),

	// Triangle 4 (front face right triangle from top view)
	Vec3(1.0f,  -1.0f,  1.0f),
	Vec3(-1.0f,  -1.0f,  1.0f),
	Vec3(1.0f,   1.0f,  1.0f),

	// Triangle 5 (front face left triangle from top view)
	Vec3(-1.0f, -1.0f,  1.0f),
	Vec3(-1.0f,  1.0f,  1.0f),
	Vec3(1.0f,   1.0f,  1.0f),

	// Triangle 6 (left face right triangle from top view)
	Vec3(-1.0f, -1.0f,  1.0f),
	Vec3(-1.0f, -1.0f, -1.0f),
	Vec3(-1.0f,  1.0f,  1.0f),

	// Triangle 7 (left face left triangle from top view)
	Vec3(-1.0f, -1.0f, -1.0f),
	Vec3(-1.0f,  1.0f, -1.0f),
	Vec3(-1.0f,  1.0f,  1.0f),

	// Triangle 8 (bottom face right triangle from top view)
	Vec3(-1.0f, -1.0f,  1.0f),
	Vec3(1.0f, -1.0f,   1.0f),
	Vec3(1.0f, -1.0f,  -1.0f),

	// Triangle 9 (bottom face left triangle from top view)
	Vec3(1.0f, -1.0f,  -1.0f),
	Vec3(-1.0f, -1.0f, -1.0f),
	Vec3(-1.0f, -1.0f,  1.0f),

	// Triangle 10 (top face right triangle from top view)
	Vec3(-1.0f,  1.0f, -1.0f),
	Vec3(1.0f,  1.0f,  -1.0f),
	Vec3(1.0f,  1.0f,   1.0f),

	// Triangle 11 (top face left triangle from top view)
	Vec3(1.0f,  1.0f,   1.0f),
	Vec3(-1.0f,  1.0f,  1.0f),
	Vec3(-1.0f,  1.0f, -1.0f)
};

VertexTexCoord g_CubeVertices_texCoord[] =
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

	// Triangle 6
	Vec2f(0.0f, 0.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 7
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 8
	Vec2f(0.0f, 0.0f),
	Vec2f(1.0f, 0.0f),
	Vec2f(1.0f, 1.0f),

	// Triangle 9
	Vec2f(1.0f, 1.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 10
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 11
	Vec2f(1.0f, 0.0f),
	Vec2f(0.0f, 0.0f),
	Vec2f(0.0f, 1.0f)
};

VertexNorm g_CubeVertices_norm[] =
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

	// Triangle 6
	Vec3f(-0.6f, -0.6f,  0.6f),
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f,  0.6f),

	// Triangle 7
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f,  0.6f),

	// Triangle 8
	Vec3f(-0.6f, -0.6f,  0.6f),
	Vec3f(0.6f, -0.6f,  0.6f),
	Vec3f(0.6f, -0.6f, -0.6f),

	// Triangle 9
	Vec3f(0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f, -0.6f,  0.6f),

	// Triangle 10
	Vec3f(-0.6f, 0.6f, -0.6f),
	Vec3f(0.6f, 0.6f, -0.6f),
	Vec3f(0.6f, 0.6f,  0.6f),

	// Triangle 11
	Vec3f(0.6f, 0.6f,  0.6f),
	Vec3f(-0.6f, 0.6f,  0.6f),
	Vec3f(-0.6f, 0.6f, -0.6f)
};

VertexColor g_CubeVertices_color[] =
{
	 Vec3(0.0f, 0.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 1.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 1.0f),
	 Vec3(0.0f, 0.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 1.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 1.0f),
	 Vec3(0.0f, 0.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 1.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 1.0f),
	 Vec3(0.0f, 0.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 1.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 1.0f),
	 Vec3(0.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(-1.0f, 0.0f, -1.0f),
	 Vec3(0.0f, -1.0f, 1.0f)
};


unsigned int NumCubeVerts = sizeof(g_CubeVertices_pos) / sizeof(g_CubeVertices_pos[0]);
unsigned int NumCubeIndices = sizeof(g_CubeIndices) / sizeof(g_CubeIndices[0]);


CubeMesh::CubeMesh()
	: Mesh(NumCubeVerts, NumCubeIndices),
	VBVBuffer_pos(sizeof(g_CubeVertices_pos), sizeof(VertexPos), g_CubeVertices_pos),
	VBVBuffer_color(sizeof(g_CubeVertices_color), sizeof(VertexColor), g_CubeVertices_color),
	VBVBuffer_norm(sizeof(g_CubeVertices_norm), sizeof(VertexNorm), g_CubeVertices_norm),
	VBVBuffer_tex(sizeof(g_CubeVertices_texCoord), sizeof(VertexTexCoord), g_CubeVertices_texCoord),
	IBVBuffer(sizeof(g_CubeIndices), g_CubeIndices)
{
}

CubeMesh::~CubeMesh()
{
}

void CubeMesh::ActivateMesh()
{
	// ---------------------------------------------
	//    Set (point to ) vertex: position 
	//    Set (point to ) vertex: color
	//    Set (point to ) vertex: norm
	//    Set (point to ) vertex: texCoord
	// ---------------------------------------------
	this->VBVBuffer_pos.SetActive(VertexSlot::Position);
	this->VBVBuffer_color.SetActive(VertexSlot::Color);
	this->VBVBuffer_norm.SetActive(VertexSlot::Norm);
	this->VBVBuffer_tex.SetActive(VertexSlot::TexCoord);
}

void CubeMesh::RenderIndexBuffer()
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

#include "DiamondMesh.h"
#include "MathEngine.h"
#include "DirectXDeviceMan.h"
#include "ShaderMappings.h"

using namespace Azul;

uint32_t g_DiamondIndices[] =
{
	// Triangle indices... 
	// 10 triangles, 10 * 3 verts/tri = 30 indices
	0, 1, 2,
	3, 4, 5,
	6, 7, 8,
	9, 10, 11,
	12, 13, 14,
	15, 16, 17,
	18, 19, 20,
	21, 22, 23,
	24, 25, 26,
	27, 28, 29

	//2, 4, 3, // Front face top from top view
	//1, 4, 2, // Right face top from top view
	//0, 4, 1, // Back face top from top view
	//3, 4, 0, // Left face top from top view
	//2, 3, 0, // top CW means bottom CCW
	//2, 0, 1, // top CW means bottom CCW
	//2, 3, 5, // Front face bottom from top view
	//1, 2, 5, // Right face bottom from top view
	//0, 1, 5, // Back face bottom from top view
	//3, 0, 5 // Left face bottom from top view
};

VertexPos g_DiamondVertices_pos[] =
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

	// Triangle 6 (front face bottom from top view)
	Vec3(1.0f, 0.0f, 1.0f),
	Vec3(-1.0f, 0.0f, 1.0f),
	Vec3(0.0f, -2.0f, 0.0f),

	// Triangle 7 (right face bottom from top view)
	Vec3(1.0f, 0.0f, -1.0f),
	Vec3(1.0f, 0.0f, 1.0f),
	Vec3(0.0f, -2.0f, 0.0f),

	// Triangle 8 (back face bottom from top view)
	Vec3(-1.0f, 0.0f, -1.0f),
	Vec3(1.0f, 0.0f, -1.0f),
	Vec3(0.0f, -2.0f, 0.0f),

	// Triangle 9 (left face bottom from top view)
	Vec3(-1.0f, 0.0f, 1.0f),
	Vec3(-1.0f, 0.0f, -1.0f),
	Vec3(0.0f, -2.0f, 0.0f)
};

VertexTexCoord g_DiamondVertices_texCoord[] =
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
	Vec2f(0.0f, 0.0f)
};

VertexNorm g_DiamondVertices_norm[] =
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
	Vec3f(-0.6f, -0.6f,  0.6f)
};

VertexColor g_DiamondVertices_color[] =
{
	 Vec3(0.9f, 0.8f, 0.7f),
	 Vec3(0.4f, 0.5f, 0.6f),
	 Vec3(0.3f, 0.2f, 0.1f),
	 Vec3(0.50f, 0.10f, 0.0f),
	 Vec3(0.0f, 0.50f, 0.10f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(0.8f, 0.75f, 0.9f),
	 Vec3(0.9f, 1.0f, 0.9f),
	 Vec3(0.65f, 0.5f, 0.65f),
	 Vec3(0.5f, 0.65f, 0.5f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(0.67f, 0.68f, 0.69f),
	 Vec3(0.12f, 0.51f, 0.99f),
	 Vec3(0.15f, 0.48f, 0.97f),
	 Vec3(0.32f, 0.46f, 0.95f),
	 Vec3(1.0f, 0.25f, 0.85f),
	 Vec3(1.0f, 0.79f, 0.42f),
	 Vec3(0.79f, 1.0f, 0.44f),
	 Vec3(1.0f, 0.79f, 0.49f),
	 Vec3(0.42f, 0.44f, 0.46f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(0.0f, 1.0f, 1.0f),
	 Vec3(1.0f, 0.0f, 1.0f),
	 Vec3(1.0f, 1.0f, 0.0f),
	 Vec3(1.0f, 1.0f, 1.0f),
	 Vec3(0.0f, 0.0f, 0.0f)
};

unsigned int NumDiamondVerts = sizeof(g_DiamondVertices_pos) / sizeof(g_DiamondVertices_pos[0]);
unsigned int NumDiamondIndices = sizeof(g_DiamondIndices) / sizeof(g_DiamondIndices[0]);


DiamondMesh::DiamondMesh()
	: Mesh(NumDiamondVerts, NumDiamondIndices),
	VBVBuffer_pos(sizeof(g_DiamondVertices_pos), sizeof(VertexPos), g_DiamondVertices_pos),
	VBVBuffer_color(sizeof(g_DiamondVertices_color), sizeof(VertexColor), g_DiamondVertices_color),
	VBVBuffer_tex(sizeof(g_DiamondVertices_texCoord), sizeof(VertexTexCoord), g_DiamondVertices_texCoord),
	VBVBuffer_norm(sizeof(g_DiamondVertices_norm), sizeof(VertexNorm), g_DiamondVertices_norm),
	IBVBuffer(sizeof(g_DiamondIndices), g_DiamondIndices)
{
}

DiamondMesh::~DiamondMesh()
{
}

void DiamondMesh::ActivateMesh()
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

void DiamondMesh::RenderIndexBuffer()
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

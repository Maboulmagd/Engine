#include "CrossMesh.h"
#include "MathEngine.h"
#include "DirectXDeviceMan.h"
#include "ShaderMappings.h"

using namespace Azul;

uint32_t g_CrossIndices[] =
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
	34,33,35,

	37,36,38,
	40,39,41,
	43,42,44,
	46,45,47,
	49,48,50,
	52,51,53,
	55,54,56,
	58,57,59,
	61,60,62,
	64,63,65,
	//67,66,68,
	//70,69,71

	67,66,68,
	70,69,71,
	73,72,74,
	76,75,77,
	79,78,80,
	82,81,83,
	85,84,86,
	88,87,89,
	91,90,92,
	94,93,95


};

VertexPos g_CrossVertices_pos[] =
{
	// First 12 triangles are first (vertical) cuboid (3d rectangle)
	// Triangle 0 (front face right triangle from top view)
	Vec3(1.0f, -2.0f, 1.0f),
	Vec3(-1.0f, -2.0f, 1.0f),
	Vec3(1.0f, 2.0f, 1.0f),

	// Triangle 1 (front face left triangle from top view)
	Vec3(-1.0f, -2.0f, 1.0f),
	Vec3(-1.0f, 2.0f, 1.0f),
	Vec3(1.0f, 2.0f, 1.0f),

	// Triangle 2 (right face right triangle from top view)
	Vec3(1.0f, -2.0f, -1.0f),
	Vec3(1.0f, -2.0f, 1.0f),
	Vec3(1.0f, 2.0f, -1.0f),

	// Triangle 3 (right face left triangle from top view)
	Vec3(1.0f, -2.0f, 1.0f),
	Vec3(1.0f, 2.0f, 1.0f),
	Vec3(1.0f, 2.0f, -1.0f),

	// Triangle 4 (back face right triangle from top view)
	Vec3(-1.0f, 2.0f, -1.0f),
	Vec3(-1.0f, -2.0f, -1.0f),
	Vec3(1.0f, -2.0f, -1.0f),

	// Triangle 5 (back face left triangle from top view)
	Vec3(1.0f, -2.0f, -1.0f),
	Vec3(1.0f, 2.0f, -1.0f),
	Vec3(-1.0f, 2.0f, -1.0f),

	// Triangle 6 (left face right triangle from top view)
	Vec3(-1.0f, -2.0f, 1.0f),
	Vec3(-1.0f, -2.0f, -1.0f),
	Vec3(-1.0f, 2.0f, 1.0f),

	// Triangle 7 (left face left triangle from top view)
	Vec3(-1.0f, -2.0f, -1.0f),
	Vec3(-1.0f, 2.0f, -1.0f),
	Vec3(-1.0f, 2.0f, 1.0f),

	// Triangle 8 (top face right triangle from top view)
	Vec3(-1.0f, 2.0f, -1.0f),
	Vec3(1.0f, 2.0f, -1.0f),
	Vec3(1.0f, 2.0f, 1.0f),

	// Triangle 9 (top face left triangle from top view)
	Vec3(1.0f, 2.0f, 1.0f),
	Vec3(-1.0f, 2.0f, 1.0f),
	Vec3(-1.0f, 2.0f, -1.0f),

	// Triangle 10 (bottom face right triangle from top view)
	Vec3(-1.0f, -2.0f, 1.0f),
	Vec3(1.0f, -2.0f, 1.0f),
	Vec3(1.0f, -2.0f, -1.0f),

	// Triangle 11 (bottom face left triangle from top view)
	Vec3(1.0f, -2.0f, -1.0f),
	Vec3(-1.0f, -2.0f, -1.0f),
	Vec3(-1.0f, -2.0f, 1.0f),

	// Second 10 triangles are right (horizontal) cuboid (3d rectangle)
	// Triangle 12 (right cuboid front face right triangle from top view)
	Vec3(2.0f, -1.0f, 1.0f),
	Vec3(1.0f, -1.0f, 1.0f),
	Vec3(2.0f, 1.0f, 1.0f),

	// Triangle 13 (right cuboid front face left triangle from top view)
	Vec3(1.0f, -1.0f, 1.0f),
	Vec3(1.0f, 1.0f, -1.0f),
	Vec3(2.0f, 1.0f, 1.0f),

	// Triangle 14 (right cuboid right face right triangle from top view)
	Vec3(2.0f, -1.0f, -1.0f),
	Vec3(2.0f, -1.0f, 1.0f),
	Vec3(2.0f, 1.0f, -1.0f),

	// Triangle 15 (right cuboid right face left triangle from top view)
	Vec3(2.0f, -1.0f, 1.0f),
	Vec3(2.0f, 1.0f, 1.0f),
	Vec3(2.0f, 1.0f, -1.0f),

	// Triangle 16 (right cuboid top face right triangle from top view)
	Vec3(2.0f, 1.0f, 1.0f),
	Vec3(1.0f, 1.0f, 1.0f),
	Vec3(2.0f, 1.0f, -1.0f),

	// Triangle 17 (right cuboid top face left triangle from top view)
	Vec3(1.0f, 1.0f, 1.0f),
	Vec3(1.0f, 1.0f, -1.0f),
	Vec3(2.0f, 1.0f, -1.0f),

	// Triangle 18 (right cuboid back face right triangle from top view)
	Vec3(2.0f, -1.0f, -1.0f),
	Vec3(1.0f, -1.0f, -1.0f),
	Vec3(2.0f, 1.0f, -1.0f),

	// Triangle 19 (right cuboid back face left triangle from top view)
	Vec3(1.0f, -1.0f, -1.0f),
	Vec3(1.0f, 1.0f, -1.0f),
	Vec3(2.0f, 1.0f, -1.0f),
	
	// Triangle 20 (right cuboid bottom face right triangle from top view)
	Vec3(2.0f, -1.0f, -1.0f),
	Vec3(1.0f, -1.0f, 1.0f),
	Vec3(2.0f, -1.0f, -1.0f),

	// Triangle 21 (right cuboid bottom face left triangle from top view)
	Vec3(1.0f, -1.0f, 1.0f),
	Vec3(1.0f, -1.0f, -1.0f),
	Vec3(2.0f, -1.0f, -1.0f),

	// Third 10 triangles are left (horizontal) cuboid (3d rectangle)
	// Triangle 22 (left cuboid front face right triangle from top view)
	Vec3(-1.0f, -1.0f, 1.0f),
	Vec3(-2.0f, -1.0f, 1.0f),
	Vec3(-1.0f, 1.0f, 1.0f),

	// Triangle 23 (left cuboid front face left triangle from top view)
	Vec3(-2.0f, -1.0f, 1.0f),
	Vec3(-2.0f, 1.0f, 1.0f),
	Vec3(-1.0f, 1.0f, 1.0f),

	// Triangle 24 (left cuboid left face right triangle from top view)
	Vec3(-2.0f, -1.0f, 1.0f),
	Vec3(-2.0f, -1.0f, -1.0f),
	Vec3(-2.0f, 1.0f, 1.0f),

	// Triangle 25 (left cuboid left face left triangle from top view)
	Vec3(-2.0f, -1.0f, -1.0f),
	Vec3(-2.0f, 1.0f, -1.0f),
	Vec3(-2.0f, 1.0f, 1.0f),

	// Triangle 26 (left cuboid top face right triangle from top view)
	Vec3(-1.0f, 1.0f, 1.0f),
	Vec3(-2.0f, 1.0f, 1.0f),
	Vec3(1.0f, 1.0f, -1.0f),

	// Triangle 27 (left cuboid top face left triangle from top view)
	Vec3(-2.0f, 1.0f, 1.0f),
	Vec3(-2.0f, 1.0f, -1.0f),
	Vec3(-1.0f, 1.0f, -1.0f),

	// Triangle 28 (left cuboid back face right triangle from top view)
	Vec3(-1.0f, -1.0f, -1.0f),
	Vec3(-2.0f, -1.0f, -1.0f),
	Vec3(-1.0f, 1.0f, -1.0f),

	// Triangle 29 (left cuboid back face left triangle from top view)
	Vec3(-2.0f, -1.0f, -1.0f),
	Vec3(-2.0f, 1.0f, -1.0f),
	Vec3(-1.0f, 1.0f, -1.0f),

	// Triangle 30 (left cuboid bottom face right triangle from top view)
	Vec3(-1.0f, -1.0f, 1.0f),
	Vec3(-2.0f, -1.0f, 1.0f),
	Vec3(-1.0f, -1.0f, -1.0f),

	// Triangle 31 (left cuboid bottom face left triangle from top view)
	Vec3(-2.0f, -1.0f, 1.0f),
	Vec3(-2.0f, -1.0f, -1.0f),
	Vec3(-1.0f, -1.0f, -1.0f),
};

VertexTexCoord g_CrossVertices_texCoord[] =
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
	Vec2f(0.0f, 1.0f),

	// Triangle 12
	Vec2f(0.0f, 0.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),

	// Triangle 13
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 14
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 15
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 16
	Vec2f(1.0f, 1.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 17
	Vec2f(0.0f, 1.0f),
	Vec2f(0.0f, 0.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 18
	Vec2f(0.0f, 0.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 19
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 20
	Vec2f(0.0f, 0.0f),
	Vec2f(1.0f, 0.0f),
	Vec2f(1.0f, 1.0f),

	// Triangle 21
	Vec2f(1.0f, 1.0f),
	Vec2f(0.0f, 1.0f),
	Vec2f(0.0f, 0.0f),

	// Triangle 22
	Vec2f(0.0f, 1.0f),
	Vec2f(1.0f, 1.0f),
	Vec2f(1.0f, 0.0f),

	// Triangle 23
	Vec2f(1.0f, 0.0f),
	Vec2f(0.0f, 0.0f),
	Vec2f(0.0f, 1.0f)
};

VertexNorm g_CrossVertices_norm[] =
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
	Vec3f(-0.6f, 0.6f, -0.6f),

	// Triangle 12
	Vec3f(-0.6f,  0.6f, -0.6f),
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(0.6f,  -0.6f, -0.6f),

	// Triangle 13
	Vec3f(0.6f, -0.6f, -0.6f),
	Vec3f(0.6f,  0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f, -0.6f),

	// Triangle 14
	Vec3f(0.6f, -0.6f, -0.6f),
	Vec3f(0.6f, -0.6f,  0.6f),
	Vec3f(0.6f,  0.6f, -0.6f),

	// Triangle 15
	Vec3f(0.6f, -0.6f,  0.6f),
	Vec3f(0.6f,  0.6f,  0.6f),
	Vec3f(0.6f,  0.6f, -0.6f),

	// Triangle 16
	Vec3f(0.6f, -0.6f, 0.6f),
	Vec3f(-0.6f, -0.6f, 0.6f),
	Vec3f(0.6f,  0.6f, 0.6f),

	// Triangle 17
	Vec3f(-0.6f, -0.6f, 0.6f),
	Vec3f(-0.6f,  0.6f, 0.6f),
	Vec3f(0.6f,  0.6f, 0.6f),

	// Triangle 18
	Vec3f(-0.6f, -0.6f,  0.6f),
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f,  0.6f),

	// Triangle 19
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f, -0.6f),
	Vec3f(-0.6f,  0.6f,  0.6f),

	// Triangle 20
	Vec3f(-0.6f, -0.6f,  0.6f),
	Vec3f(0.6f, -0.6f,  0.6f),
	Vec3f(0.6f, -0.6f, -0.6f),

	// Triangle 21
	Vec3f(0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f, -0.6f, -0.6f),
	Vec3f(-0.6f, -0.6f,  0.6f),

	// Triangle 22
	Vec3f(-0.6f, 0.6f, -0.6f),
	Vec3f(0.6f, 0.6f, -0.6f),
	Vec3f(0.6f, 0.6f,  0.6f),

	// Triangle 23
	Vec3f(0.6f, 0.6f,  0.6f),
	Vec3f(-0.6f, 0.6f,  0.6f),
	Vec3f(-0.6f, 0.6f, -0.6f)
};

VertexColor g_CrossVertices_color[] =
{
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(-1.0f, 0.0f, -1.0f),
	 Vec3(0.0f, -1.0f, 1.0f),
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 0.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 0.0f) ,
	 Vec3(0.0f, 1.0f, 1.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(1.0f, 1.0f, 1.0f) ,
	 Vec3(0.0f, 1.0f, 0.0f) ,
	 Vec3(1.0f, 0.0f, 1.0f) ,
	 Vec3(-1.0f, 0.0f, -1.0f),
	 Vec3(0.0f, -1.0f, 1.0f)
};


unsigned int NumCrossVerts = sizeof(g_CrossVertices_pos) / sizeof(g_CrossVertices_pos[0]);
unsigned int NumCrossIndices = sizeof(g_CrossIndices) / sizeof(g_CrossIndices[0]);


CrossMesh::CrossMesh()
	: Mesh(NumCrossVerts, NumCrossIndices),
	VBVBuffer_pos(sizeof(g_CrossVertices_pos), sizeof(VertexPos), g_CrossVertices_pos),
	VBVBuffer_color(sizeof(g_CrossVertices_color), sizeof(VertexColor), g_CrossVertices_color),
	VBVBuffer_norm(sizeof(g_CrossVertices_norm), sizeof(VertexNorm), g_CrossVertices_norm),
	VBVBuffer_tex(sizeof(g_CrossVertices_texCoord), sizeof(VertexTexCoord), g_CrossVertices_texCoord),
	IBVBuffer(sizeof(g_CrossIndices), g_CrossIndices)
{
}

CrossMesh::~CrossMesh()
{
	// remove anything dynamic here
}

void CrossMesh::ActivateMesh()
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

void CrossMesh::RenderIndexBuffer()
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

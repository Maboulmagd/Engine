//--------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//--------------------------------------------------------------

#include <d3d11.h>
#include <d3dcompiler.h>

#include "Game.h"
#include "Engine.h"
#include "MathEngine.h"
#include "DirectXDeviceMan.h"
#include "Colors.h"

#include "GameObjectMan.h"
#include "GameObject.h"
#include "GameObjectOrbit.h"
#include "GameObjectHorizontal.h"
#include "GameObjectVertical.h"
#include "GameObjectBounce.h"

#include "GraphicsObject_ColorByVertex.h"
#include "GraphicsObject_Wireframe.h"
#include "GraphicsObject_FlatTexture.h"
#include "GraphicsObject_LightTexture.h"
#include "GraphicsObject_ConstColor_Wireframe.h"
#include "GraphicsObject_ConstColor_Fill.h"

#include "ShaderObjectNodeMan.h"
#include "ShaderObject.h"
#include "ShaderObject_ColorByVertex.h"
#include "ShaderObject_FlatTexture.h"
#include "ShaderObject_LightTexture.h"
#include "ShaderObject_ConstColor.h"

#include "MeshNodeMan.h"
#include "Mesh.h"
#include "CubeMesh.h"
#include "PyramidMesh.h"
#include "DiamondMesh.h"
#include "CrossMesh.h"

#include "CameraNodeMan.h"
#include "Camera.h"
#include "CameraFront.h"
#include "CameraTop.h"
#include "CameraBack.h"
#include "CameraUnder.h"

#include "TextureObjectNodeMan.h"
#include "TextureObject_Duckweed.h"
#include "TextureObject_Brick.h"
#include "TextureObject_Stone.h"
#include "TextureObject_Rocks.h"

using namespace Azul;

Game::Game(const char *const pName, int width, int height)
	: Engine(pName, width, height)
{
}

Game::~Game()
{
}

//-----------------------------------------------------------------------------
// Game::LoadContent()
//		Allows you to load all content needed for your engine,
//	    such as objects, graphics, etc.
//-----------------------------------------------------------------------------
bool Game::LoadContent()
{
	CameraNodeMan::Create();
	MeshNodeMan::Create();
	ShaderObjectNodeMan::Create();
	GameObjectMan::Create();
	TextureObjectNodeMan::Create();

	// ---------------------------------
	//  Camera - Setup
	// ---------------------------------
	{
		Camera* pCameraFront = new CameraFront(Camera::Name::CameraFront, GetAspectRatio());
		assert(pCameraFront);

		CameraNodeMan::Add(Camera::Name::CameraFront, pCameraFront);
		//CameraNodeMan::Dump();

		CameraNode* pCameraNode;
		pCameraNode = CameraNodeMan::Find(Camera::Name::CameraFront);
		assert(pCameraNode);

		CameraNodeMan::SetCurrCamera(pCameraFront);// Front is default


		Camera* pCameraTop = new CameraTop(Camera::Name::CameraTop, GetAspectRatio());
		assert(pCameraTop);

		CameraNodeMan::Add(Camera::Name::CameraTop, pCameraTop);
		//CameraNodeMan::Dump();

		pCameraNode = CameraNodeMan::Find(Camera::Name::CameraTop);
		assert(pCameraNode);


		Camera* pCameraBack = new CameraBack(Camera::Name::CameraBack, GetAspectRatio());
		assert(pCameraBack);

		CameraNodeMan::Add(Camera::Name::CameraBack, pCameraBack);
		//CameraNodeMan::Dump();

		pCameraNode = CameraNodeMan::Find(Camera::Name::CameraBack);
		assert(pCameraNode);


		Camera* pCameraUnder = new CameraUnder(Camera::Name::CameraUnder, GetAspectRatio());
		assert(pCameraUnder);

		CameraNodeMan::Add(Camera::Name::CameraUnder, pCameraUnder);
		//CameraNodeMan::Dump();

		pCameraNode = CameraNodeMan::Find(Camera::Name::CameraUnder);
		assert(pCameraNode);
	}

	// ------------------------------------------
	//   Meshes + Shaders --> GraphicsObject
	// -------------------------------------------
	{
		// ---------------------------------
		//  Meshes - Cube and Pyramid
		// ---------------------------------
		Mesh* pMeshCube = new CubeMesh();
		assert(pMeshCube);

		MeshNodeMan::Add(Mesh::Name::CUBE, pMeshCube);
		//MeshNodeMan::Dump();

		MeshNode* pMeshNode;
		pMeshNode = MeshNodeMan::Find(Mesh::Name::CUBE);
		assert(pMeshNode);

		Mesh* pMeshPyramid = new PyramidMesh();
		assert(pMeshPyramid);

		MeshNodeMan::Add(Mesh::Name::PYRAMID, pMeshPyramid);
		//MeshNodeMan::Dump();

		pMeshNode = MeshNodeMan::Find(Mesh::Name::PYRAMID);
		assert(pMeshNode);

		Mesh* pMeshDiamond = new DiamondMesh();
		assert(pMeshDiamond);

		MeshNodeMan::Add(Mesh::Name::DIAMOND, pMeshDiamond);
		//MeshNodeMan::Dump();

		pMeshNode = MeshNodeMan::Find(Mesh::Name::DIAMOND);
		assert(pMeshNode);

		Mesh* pMeshCross = new CrossMesh();
		assert(pMeshCross);

		MeshNodeMan::Add(Mesh::Name::CROSS, pMeshCross);
		//MeshNodeMan::Dump();

		pMeshNode = MeshNodeMan::Find(Mesh::Name::CROSS);
		assert(pMeshNode);

		// --------------------------------
		//  ShaderObjects -- ColorByVertex + FlatTexture + LightTexture + ConstColor
		// --------------------------------
		ShaderObject* pShaderColorByVertex = new ShaderObject_ColorByVertex(ShaderObject::Name::ColorByVertex);
		assert(pShaderColorByVertex);

		ShaderObjectNodeMan::Add(pShaderColorByVertex);
		//ShaderObjectNodeMan::Dump();

		ShaderObjectNode* pShaderObjectNode;
		pShaderObjectNode = ShaderObjectNodeMan::Find(ShaderObject::Name::ColorByVertex);
		assert(pShaderObjectNode);

		ShaderObject* pShaderFlatTexture = new ShaderObject_FlatTexture(ShaderObject::Name::FlatTexture);
		assert(pShaderFlatTexture);

		ShaderObjectNodeMan::Add(pShaderFlatTexture);
		//ShaderObjectNodeMan::Dump();

		pShaderObjectNode = ShaderObjectNodeMan::Find(ShaderObject::Name::FlatTexture);
		assert(pShaderObjectNode);

		ShaderObject* pShaderLightTexture = new ShaderObject_LightTexture(ShaderObject::Name::LightTexture);
		assert(pShaderLightTexture);

		ShaderObjectNodeMan::Add(pShaderLightTexture);
		//ShaderObjectNodeMan::Dump();

		pShaderObjectNode = ShaderObjectNodeMan::Find(ShaderObject::Name::LightTexture);
		assert(pShaderObjectNode);

		ShaderObject* pShaderConstColor = new ShaderObject_ConstColor(ShaderObject::Name::ConstColor);
		assert(pShaderConstColor);

		ShaderObjectNodeMan::Add(pShaderConstColor);
		//ShaderObjectNodeMan::Dump();

		pShaderObjectNode = ShaderObjectNodeMan::Find(ShaderObject::Name::ConstColor);
		assert(pShaderObjectNode);

		// -----------------------------------
		//  Texture
		// -----------------------------------
		TextureObject* pTextureObjectDuckweed = new TextureObject_Duckweed(TextureObject::Name::Duckweed, L"Duckweed.tga");
		assert(pTextureObjectDuckweed);

		TextureObjectNodeMan::Add(pTextureObjectDuckweed);
		TextureObjectNodeMan::Dump();
		
		TextureObjectNode* pTextureObjectNode;
		pTextureObjectNode = TextureObjectNodeMan::Find(TextureObject::Name::Duckweed);
		assert(pTextureObjectNode);


		TextureObject* pTextureObjectBrick = new TextureObject_Brick(TextureObject::Name::Brick, L"RedBrick.tga");
		assert(pTextureObjectBrick);

		TextureObjectNodeMan::Add(pTextureObjectBrick);
		TextureObjectNodeMan::Dump();

		pTextureObjectNode = TextureObjectNodeMan::Find(TextureObject::Name::Brick);
		assert(pTextureObjectNode);


		TextureObject* pTextureObjectStone = new TextureObject_Stone(TextureObject::Name::Stone, L"Stone.tga");
		assert(pTextureObjectStone);

		TextureObjectNodeMan::Add(pTextureObjectStone);
		TextureObjectNodeMan::Dump();

		pTextureObjectNode = TextureObjectNodeMan::Find(TextureObject::Name::Stone);
		assert(pTextureObjectNode);


		TextureObject* pTextureObjectRocks = new TextureObject_Rocks(TextureObject::Name::Rocks, L"Rocks.tga");
		assert(pTextureObjectRocks);

		TextureObjectNodeMan::Add(pTextureObjectRocks);
		TextureObjectNodeMan::Dump();

		pTextureObjectNode = TextureObjectNodeMan::Find(TextureObject::Name::Rocks);
		assert(pTextureObjectNode);

		// --------------------------------
		//  Graphics Object -- needs mesh + shader + (optionally) texture
		// --------------------------------

		// Pyramid mesh combinations
			// Color by Vertex - Wireframe, Color by Vertex - Fill, Const Color, Const Color - Wireframe, Const Color - Fill
			GraphicsObject* pGraphicsObjPyramidFill = new GraphicsObject_ColorByVertex(pMeshPyramid, pShaderColorByVertex);
			GraphicsObject* pGraphicsObjPyramidWireframe = new GraphicsObject_Wireframe(pMeshPyramid, pShaderColorByVertex);

			Vec3 constColorPyramid(0.65f, 0.25f, 1.0f);
			GraphicsObject* pGraphicsObjPyramidConstColorWireframe = new GraphicsObject_ConstColor_Wireframe(pMeshPyramid, pShaderConstColor, constColorPyramid);
			//GraphicsObject* pGraphicsObjPyramidConstColorFill = new GraphicsObject_ConstColor_Fill(pMeshPyramid, pShaderConstColor, constColorPyramid);

			// Pyramid mesh + Flat textures
			GraphicsObject* pGraphicsObjPyramidFlatTextureDuckweed = new GraphicsObject_FlatTexture(pMeshPyramid, pShaderFlatTexture, pTextureObjectDuckweed);
			GraphicsObject* pGraphicsObjPyramidFlatTextureBrick = new GraphicsObject_FlatTexture(pMeshPyramid, pShaderFlatTexture, pTextureObjectBrick);
			GraphicsObject* pGraphicsObjPyramidFlatTextureStone = new GraphicsObject_FlatTexture(pMeshPyramid, pShaderFlatTexture, pTextureObjectStone);
			GraphicsObject* pGraphicsObjPyramidFlatTextureRocks = new GraphicsObject_FlatTexture(pMeshPyramid, pShaderFlatTexture, pTextureObjectRocks);

			// Pyramid mesh + textures + Lighting
			//Vec3 LightColorPyramid(1, 0, 1);
			//Vec3 LightPosPyramid(0, 100, 0);
			//LightColorPyramid *= 4.5f;
			//GraphicsObject* pGraphicsObjPyramidLightTextureDuckweed = new GraphicsObject_LightTexture(pMeshPyramid, pShaderLightTexture, pTextureObjectDuckweed,
			//	LightColorPyramid, LightPosPyramid);
			//GraphicsObject* pGraphicsObjPyramidLightTextureBrick = new GraphicsObject_LightTexture(pMeshPyramid, pShaderLightTexture, pTextureObjectBrick,
			//	LightColorPyramid, LightPosPyramid);
			//GraphicsObject* pGraphicsObjPyramidLightTextureStone = new GraphicsObject_LightTexture(pMeshPyramid, pShaderLightTexture, pTextureObjectStone,
			//	LightColorPyramid, LightPosPyramid);
			//GraphicsObject* pGraphicsObjPyramidLightTextureRocks = new GraphicsObject_LightTexture(pMeshPyramid, pShaderLightTexture, pTextureObjectRocks,
			//	LightColorPyramid, LightPosPyramid);

		// Cube mesh combinations
			// Color by Vertex - Wireframe, Color by Vertex - Fill, Const Color, Const Color - Wireframe, Const Color - Fill
			//GraphicsObject* pGraphicsObjCubeFill = new GraphicsObject_ColorByVertex(pMeshCube, pShaderColorByVertex);
			GraphicsObject* pGraphicsObjCubeWireframe = new GraphicsObject_Wireframe(pMeshCube, pShaderColorByVertex);

			Vec3 constColorCubeWireFrame(0.8f, 1.0f, 0.2f);
			GraphicsObject* pGraphicsObjCubeConstColorWireframe = new GraphicsObject_ConstColor_Wireframe(pMeshCube, pShaderConstColor, constColorCubeWireFrame);
			Vec3 constColorCubeFill(0.5f, 0.75f, 1.0f);
			GraphicsObject* pGraphicsObjCubeConstColorFill = new GraphicsObject_ConstColor_Fill(pMeshCube, pShaderConstColor, constColorCubeFill);

			// Cube mesh + Flat textures
			GraphicsObject* pGraphicsObjCubeFlatTextureDuckweed = new GraphicsObject_FlatTexture(pMeshCube, pShaderFlatTexture, pTextureObjectDuckweed);
			GraphicsObject* pGraphicsObjCubeFlatTextureBrick = new GraphicsObject_FlatTexture(pMeshCube, pShaderFlatTexture, pTextureObjectBrick);
			GraphicsObject* pGraphicsObjCubeFlatTextureStone = new GraphicsObject_FlatTexture(pMeshCube, pShaderFlatTexture, pTextureObjectStone);
			GraphicsObject* pGraphicsObjCubeFlatTextureRocks = new GraphicsObject_FlatTexture(pMeshCube, pShaderFlatTexture, pTextureObjectRocks);

			// Cube mesh + textures + Lighting
			//Vec3 LightColorCube(1, 0, 1);
			//Vec3 LightPosCube(0, 100, 0);
			//LightColorCube *= 4.5f;
			//GraphicsObject* pGraphicsObjCubeLightTextureDuckweed = new GraphicsObject_LightTexture(pMeshCube, pShaderLightTexture, pTextureObjectDuckweed,
			//	LightColorCube, LightPosCube);
			//GraphicsObject* pGraphicsObjCubeLightTextureBrick = new GraphicsObject_LightTexture(pMeshCube, pShaderLightTexture, pTextureObjectBrick,
			//	LightColorCube, LightPosCube);
			//GraphicsObject* pGraphicsObjCubeLightTextureStone = new GraphicsObject_LightTexture(pMeshCube, pShaderLightTexture, pTextureObjectStone,
			//	LightColorCube, LightPosCube);
			//GraphicsObject* pGraphicsObjCubeLightTextureRocks = new GraphicsObject_LightTexture(pMeshCube, pShaderLightTexture, pTextureObjectRocks,
			//	LightColorCube, LightPosCube);

		// Diamond mesh combinations
			// Color by Vertex - Wireframe, Color by Vertex - Fill, Const Color, Const Color - Wireframe, Const Color - Fill
			GraphicsObject* pGraphicsObjDiamondFill = new GraphicsObject_ColorByVertex(pMeshDiamond, pShaderColorByVertex);
			GraphicsObject* pGraphicsObjDiamondWireframe = new GraphicsObject_Wireframe(pMeshDiamond, pShaderColorByVertex);

			Vec3 constColorDiamond(0.5f, 0.5f, 0.9f);
			GraphicsObject* pGraphicsObjDiamondConstColorWireframe = new GraphicsObject_ConstColor_Wireframe(pMeshDiamond, pShaderConstColor, constColorDiamond);
			//GraphicsObject* pGraphicsObjDiamondConstColorFill = new GraphicsObject_ConstColor_Fill(pMeshDiamond, pShaderConstColor, constColorDiamond);

			// Diamond mesh + Flat textures
			//GraphicsObject* pGraphicsObjDiamondFlatTextureDuckweed = new GraphicsObject_FlatTexture(pMeshDiamond, pShaderFlatTexture, pTextureObjectDuckweed);
			//GraphicsObject* pGraphicsObjDiamondFlatTextureBrick = new GraphicsObject_FlatTexture(pMeshDiamond, pShaderFlatTexture, pTextureObjectBrick);
			//GraphicsObject* pGraphicsObjDiamondFlatTextureStone = new GraphicsObject_FlatTexture(pMeshDiamond, pShaderFlatTexture, pTextureObjectStone);
			//GraphicsObject* pGraphicsObjDiamondFlatTextureRocks = new GraphicsObject_FlatTexture(pMeshDiamond, pShaderFlatTexture, pTextureObjectRocks);

			// Diamond mesh + textures + Lighting
			Vec3 LightPosDiamond(0, -10, 0);

			Vec3 LightColorDiamondDuckweed(0.5, 0.5, 0.5);
			LightColorDiamondDuckweed *= 2.75f;
			GraphicsObject* pGraphicsObjDiamondLightTextureDuckweed = new GraphicsObject_LightTexture(pMeshDiamond, pShaderLightTexture, pTextureObjectDuckweed,
				LightColorDiamondDuckweed, LightPosDiamond);

			Vec3 LightColorDiamondBrick(0, 1, 1);
			LightColorDiamondBrick *= 2.25f;
			GraphicsObject* pGraphicsObjDiamondLightTextureBrick = new GraphicsObject_LightTexture(pMeshDiamond, pShaderLightTexture, pTextureObjectBrick,
				LightColorDiamondBrick, LightPosDiamond);

			Vec3 LightColorDiamondStone(1, 1, 0);
			LightColorDiamondStone *= 1.75f;
			GraphicsObject* pGraphicsObjDiamondLightTextureStone = new GraphicsObject_LightTexture(pMeshDiamond, pShaderLightTexture, pTextureObjectStone,
				LightColorDiamondStone, LightPosDiamond);

			Vec3 LightColorDiamondRocks(1, 0, 1);
			LightColorDiamondRocks *= 1.25f;
			GraphicsObject* pGraphicsObjDiamondLightTextureRocks = new GraphicsObject_LightTexture(pMeshDiamond, pShaderLightTexture, pTextureObjectRocks,
				LightColorDiamondRocks, LightPosDiamond);
			
		// Cross mesh combinations
			// Color by Vertex - Wireframe, Color by Vertex - Fill, Const Color, Const Color - Wireframe, Const Color - Fill
			GraphicsObject* pGraphicsObjCrossFill = new GraphicsObject_ColorByVertex(pMeshCross, pShaderColorByVertex);
			GraphicsObject* pGraphicsObjCrossWireframe = new GraphicsObject_Wireframe(pMeshCross, pShaderColorByVertex);

			Vec3 constColorCross(0.5f, 0.5f, 0.5f);
			GraphicsObject* pGraphicsObjCrossConstColorWireframe = new GraphicsObject_ConstColor_Wireframe(pMeshCross, pShaderConstColor, constColorCross);
			//GraphicsObject* pGraphicsObjCrossConstColorFill = new GraphicsObject_ConstColor_Fill(pMeshCross, pShaderConstColor, constColorCross);

			// Cross mesh + Flat textures
			GraphicsObject* pGraphicsObjCrossFlatTextureDuckweed = new GraphicsObject_FlatTexture(pMeshCross, pShaderFlatTexture, pTextureObjectDuckweed);
			//GraphicsObject* pGraphicsObjCrossFlatTextureBrick = new GraphicsObject_FlatTexture(pMeshCross, pShaderFlatTexture, pTextureObjectBrick);
			//GraphicsObject* pGraphicsObjCrossFlatTextureStone = new GraphicsObject_FlatTexture(pMeshCross, pShaderFlatTexture, pTextureObjectStone);
			//GraphicsObject* pGraphicsObjCrossFlatTextureRocks = new GraphicsObject_FlatTexture(pMeshCross, pShaderFlatTexture, pTextureObjectRocks);

			// Cross mesh + textures + Lighting
			Vec3 LightPosCross(0, 10, 0);

			Vec3 LightColorCrossDuckweed(1, 0, 1);
			LightColorCrossDuckweed *= 1.25f;
			GraphicsObject* pGraphicsObjCrossLightTextureDuckweed = new GraphicsObject_LightTexture(pMeshCross, pShaderLightTexture, pTextureObjectDuckweed,
				LightColorCrossDuckweed, LightPosCross);

			Vec3 LightColorCrossBrick(1, 1, 0);
			LightColorCrossBrick *= 1.75f;
			GraphicsObject* pGraphicsObjCrossLightTextureBrick = new GraphicsObject_LightTexture(pMeshCross, pShaderLightTexture, pTextureObjectBrick,
				LightColorCrossBrick, LightPosCross);

			Vec3 LightColorCrossStone(0, 1, 1);
			LightColorCrossStone *= 2.25f;
			GraphicsObject* pGraphicsObjCrossLightTextureStone = new GraphicsObject_LightTexture(pMeshCross, pShaderLightTexture, pTextureObjectStone,
				LightColorCrossStone, LightPosCross);

			Vec3 LightColorCrossRocks(0.5, 0.5, 0.5);
			LightColorCrossRocks *= 2.75f;
			GraphicsObject* pGraphicsObjCrossLightTextureRocks = new GraphicsObject_LightTexture(pMeshCross, pShaderLightTexture, pTextureObjectRocks,
				LightColorCrossRocks, LightPosCross);

		// --------------------------------
		// Game Object owns the graphics object
		// --------------------------------

			//// Pyramid Flat Textures - No Lighting
			//GameObject* pGameObjPyramidFlatTextureDuckweed = new GameObjectHorizontal(pGraphicsObjPyramidFlatTextureDuckweed);
			//pGameObjPyramidFlatTextureDuckweed->SetName("Pyramid Flat Texture Duckweed");
			//pGameObjPyramidFlatTextureDuckweed->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjPyramidFlatTextureDuckweed->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjPyramidFlatTextureDuckweed->SetTranslate(-10.0f, 6.0f, -1.0f);
			//GameObjectMan::Add(pGameObjPyramidFlatTextureDuckweed);

			//GameObject* pGameObjPyramidFlatTextureBrick = new GameObjectHorizontal(pGraphicsObjPyramidFlatTextureBrick);
			//pGameObjPyramidFlatTextureBrick->SetName("Pyramid Flat Texture Brick");
			//pGameObjPyramidFlatTextureBrick->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjPyramidFlatTextureBrick->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjPyramidFlatTextureBrick->SetTranslate(-10.0f, 2.0f, -1.0f);
			//GameObjectMan::Add(pGameObjPyramidFlatTextureBrick);

			//GameObject* pGameObjPyramidFlatTextureStone = new GameObjectHorizontal(pGraphicsObjPyramidFlatTextureStone);
			//pGameObjPyramidFlatTextureStone->SetName("Pyramid Flat Texture Stone");
			//pGameObjPyramidFlatTextureStone->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjPyramidFlatTextureStone->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjPyramidFlatTextureStone->SetTranslate(-10.0f, -2.0f, -1.0f);
			//GameObjectMan::Add(pGameObjPyramidFlatTextureStone);

			//GameObject* pGameObjPyramidFlatTextureRocks = new GameObjectHorizontal(pGraphicsObjPyramidFlatTextureRocks);
			//pGameObjPyramidFlatTextureRocks->SetName("Pyramid Flat Texture Rocks");
			//pGameObjPyramidFlatTextureRocks->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjPyramidFlatTextureRocks->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjPyramidFlatTextureRocks->SetTranslate(-10.0f, -6.0f, -1.0f);
			//GameObjectMan::Add(pGameObjPyramidFlatTextureRocks);

			//// Cube Flat Textures - No Lighting
			//GameObject* pGameObjCubeFlatTextureDuckweed = new GameObjectHorizontal(pGraphicsObjCubeFlatTextureDuckweed);
			//pGameObjCubeFlatTextureDuckweed->SetName("Cube Flat Texture Duckweed");
			//pGameObjCubeFlatTextureDuckweed->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCubeFlatTextureDuckweed->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCubeFlatTextureDuckweed->SetTranslate(10.0f, -6.0f, -1.0f);
			//GameObjectMan::Add(pGameObjCubeFlatTextureDuckweed);

			//GameObject* pGameObjCubeFlatTextureBrick = new GameObjectHorizontal(pGraphicsObjCubeFlatTextureBrick);
			//pGameObjCubeFlatTextureBrick->SetName("Cube Flat Texture Brick");
			//pGameObjCubeFlatTextureBrick->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCubeFlatTextureBrick->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCubeFlatTextureBrick->SetTranslate(10.0f, -2.0f, -1.0f);
			//GameObjectMan::Add(pGameObjCubeFlatTextureBrick);

			//GameObject* pGameObjCubeFlatTextureStone = new GameObjectHorizontal(pGraphicsObjCubeFlatTextureStone);
			//pGameObjCubeFlatTextureStone->SetName("Cube Flat Texture Stone");
			//pGameObjCubeFlatTextureStone->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCubeFlatTextureStone->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCubeFlatTextureStone->SetTranslate(10.0f, 2.0f, -1.0f);
			//GameObjectMan::Add(pGameObjCubeFlatTextureStone);

			//GameObject* pGameObjCubeFlatTextureRocks = new GameObjectHorizontal(pGraphicsObjCubeFlatTextureRocks);
			//pGameObjCubeFlatTextureRocks->SetName("Cube Flat Texture Rocks");
			//pGameObjCubeFlatTextureRocks->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCubeFlatTextureRocks->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCubeFlatTextureRocks->SetTranslate(10.0f, 6.0f, -1.0f);
			//GameObjectMan::Add(pGameObjCubeFlatTextureRocks);

			//// Diamond Light Textures
			//GameObject* pGameObjDiamondLightTextureDuckweed = new GameObjectVertical(pGraphicsObjDiamondLightTextureDuckweed);
			//pGameObjDiamondLightTextureDuckweed->SetName("Diamond Light Texture Duckweed");
			//pGameObjDiamondLightTextureDuckweed->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjDiamondLightTextureDuckweed->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjDiamondLightTextureDuckweed->SetTranslate(-10.0f, 7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjDiamondLightTextureDuckweed);

			//GameObject* pGameObjDiamondLightTextureBrick = new GameObjectVertical(pGraphicsObjDiamondLightTextureBrick);
			//pGameObjDiamondLightTextureBrick->SetName("Diamond Light Texture Brick");
			//pGameObjDiamondLightTextureBrick->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjDiamondLightTextureBrick->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjDiamondLightTextureBrick->SetTranslate(-3.75f, 7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjDiamondLightTextureBrick);

			//GameObject* pGameObjDiamondLightTextureStone = new GameObjectVertical(pGraphicsObjDiamondLightTextureStone);
			//pGameObjDiamondLightTextureStone->SetName("Diamond Light Texture Stone");
			//pGameObjDiamondLightTextureStone->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjDiamondLightTextureStone->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjDiamondLightTextureStone->SetTranslate(3.75f, 7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjDiamondLightTextureStone);

			//GameObject* pGameObjDiamondLightTextureRocks = new GameObjectVertical(pGraphicsObjDiamondLightTextureRocks);
			//pGameObjDiamondLightTextureRocks->SetName("Diamond Light Texture Rocks");
			//pGameObjDiamondLightTextureRocks->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjDiamondLightTextureRocks->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjDiamondLightTextureRocks->SetTranslate(10.0f, 7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjDiamondLightTextureRocks);

			//// Cross Light Textures
			//GameObject* pGameObjCrossLightTextureDuckweed = new GameObjectVertical(pGraphicsObjCrossLightTextureDuckweed);
			//pGameObjCrossLightTextureDuckweed->SetName("Cross Light Texture Duckweed");
			//pGameObjCrossLightTextureDuckweed->SetScale(0.5f, 0.5f, 0.5f);
			//pGameObjCrossLightTextureDuckweed->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCrossLightTextureDuckweed->SetTranslate(10.0f, -7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjCrossLightTextureDuckweed);

			//GameObject* pGameObjCrossLightTextureBrick = new GameObjectVertical(pGraphicsObjCrossLightTextureBrick);
			//pGameObjCrossLightTextureBrick->SetName("Cross Light Texture Brick");
			//pGameObjCrossLightTextureBrick->SetScale(0.5f, 0.5f, 0.5f);
			//pGameObjCrossLightTextureBrick->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCrossLightTextureBrick->SetTranslate(3.75f, -7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjCrossLightTextureBrick);

			//GameObject* pGameObjCrossLightTextureStone = new GameObjectVertical(pGraphicsObjCrossLightTextureStone);
			//pGameObjCrossLightTextureStone->SetName("Cross Light Texture Stone");
			//pGameObjCrossLightTextureStone->SetScale(0.5f, 0.5f, 0.5f);
			//pGameObjCrossLightTextureStone->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCrossLightTextureStone->SetTranslate(-3.75f, -7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjCrossLightTextureStone);

			//GameObject* pGameObjCrossLightTextureRocks = new GameObjectVertical(pGraphicsObjCrossLightTextureRocks);
			//pGameObjCrossLightTextureRocks->SetName("Cross Light Texture Rocks");
			//pGameObjCrossLightTextureRocks->SetScale(0.5f, 0.5f, 0.5f);
			//pGameObjCrossLightTextureRocks->SetRotate(1.0f, 2.0f, 1.0f);
			//pGameObjCrossLightTextureRocks->SetTranslate(-10.0f, -7.5f, 1.0f);
			//GameObjectMan::Add(pGameObjCrossLightTextureRocks);

			//// Orbiting objects -> be careful of Manager adding order (object orbiting another object has to be updated after the object that is being orbited!)
			//GameObject* pGameObjPyramidColorByVertexFill = new GameObject(pGraphicsObjPyramidFill);// Orbiting this object
			//pGameObjPyramidColorByVertexFill->SetName("Pyramid Color By Vertex Fill");
			//pGameObjPyramidColorByVertexFill->SetScale(0.4f, 0.4f, 0.4f);
			//pGameObjPyramidColorByVertexFill->SetRotate(0.0f, 0.0f, 2.0f);
			//pGameObjPyramidColorByVertexFill->SetTranslate(3.5f, 3.5f, 3.5f);

			//GameObject* pGameObjCrossConstColorWireframe = new GameObjectOrbit(pGraphicsObjCrossConstColorWireframe);
			//pGameObjCrossConstColorWireframe->SetName("Cross Const Color Wireframe");
			//pGameObjCrossConstColorWireframe->SetScale(0.05f, 0.05f, 0.05f);
			//pGameObjCrossConstColorWireframe->SetRotate(0.0f, 0.0f, 3.0f);// Larger Z for more speed (greater angle)
			//pGameObjCrossConstColorWireframe->SetTranslate(3.5f, 3.5f, 3.5f);
			//pGameObjCrossConstColorWireframe->SetOrbitOffset(1.0f, 0.0f, 0.0f);

			//GameObject* pGameObjCubeConstColorWireframe = new GameObjectOrbit(pGraphicsObjCubeConstColorWireframe);
			//pGameObjCubeConstColorWireframe->SetName("Cube Const Color Wireframe");
			//pGameObjCubeConstColorWireframe->SetScale(0.25f, 0.25f, 0.25f);
			//pGameObjCubeConstColorWireframe->SetRotate(0.0f, 0.0f, 3.0f);
			//pGameObjCubeConstColorWireframe->SetTranslate(3.5f, 3.5f, 3.5f);
			//pGameObjCubeConstColorWireframe->SetOrbitOffset(2.0f, 0.0f, 0.0f);

			//GameObjectMan::Add(pGameObjCubeConstColorWireframe);
			//GameObjectMan::Add(pGameObjCrossConstColorWireframe);
			//GameObjectMan::Add(pGameObjPyramidColorByVertexFill);// Update this first since other objects are orbiting it!

			//GameObject* pGameObjDiamondColorByVertexFill = new GameObject(pGraphicsObjDiamondFill);// Orbiting this object
			//pGameObjDiamondColorByVertexFill->SetName("Diamond Color By Vertex Fill");
			//pGameObjDiamondColorByVertexFill->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjDiamondColorByVertexFill->SetRotate(2.0f, 2.0f, 2.0f);
			//pGameObjDiamondColorByVertexFill->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjCubeConstColorFill = new GameObject(pGraphicsObjCubeConstColorFill);
			//pGameObjCubeConstColorFill->SetName("Cube Const Color Fill");
			//pGameObjCubeConstColorFill->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCubeConstColorFill->SetRotate(1.0f, 2.0f, 3.0f);
			//pGameObjCubeConstColorFill->SetTranslate(-5.5f, -5.5f, -2.5f);

			//GameObject* pGameObjCrossColorByVertexWireframe = new GameObject(pGraphicsObjCrossWireframe);
			//pGameObjCrossColorByVertexWireframe->SetName("Cross Color By Vertex Wireframe");
			//pGameObjCrossColorByVertexWireframe->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCrossColorByVertexWireframe->SetRotate(2.0f, 1.0f, 3.0f);
			//pGameObjCrossColorByVertexWireframe->SetTranslate(5.5f, 5.5f, -2.5f);

			//GameObject* pGameObjCrossFlatTexture = new GameObject(pGraphicsObjCrossFlatTextureDuckweed);
			//pGameObjCrossFlatTexture->SetName("Cross Flat Texture Duckweed");
			//pGameObjCrossFlatTexture->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCrossFlatTexture->SetRotate(2.0f, 1.0f, 3.0f);
			//pGameObjCrossFlatTexture->SetTranslate(5.5f, -5.5f, 2.5f);

			//GameObject* pGameObjCrossColorByVertexFill = new GameObjectBounce(pGraphicsObjCrossFill);
			//pGameObjCrossColorByVertexFill->SetName("Cross Color By Vertex Fill");
			//pGameObjCrossColorByVertexFill->SetScale(0.75f, 0.75f, 0.75f);
			//pGameObjCrossColorByVertexFill->SetRotate(2.0f, 1.0f, 3.0f);
			//pGameObjCrossColorByVertexFill->SetTranslate(-5.5f, 5.5f, 2.5f);

			//GameObjectMan::Add(pGameObjDiamondColorByVertexFill);
			//GameObjectMan::Add(pGameObjCubeConstColorFill);
			//GameObjectMan::Add(pGameObjCrossColorByVertexWireframe);
			//GameObjectMan::Add(pGameObjCrossFlatTexture);
			//GameObjectMan::Add(pGameObjCrossColorByVertexFill);





			// Testing Meshes
			// Pyramid
			GameObject* pGameObjPyramidWireframe = new GameObject(pGraphicsObjPyramidWireframe);
			pGameObjPyramidWireframe->SetName("Pyramid Color by Vertex Wireframe");
			pGameObjPyramidWireframe->SetScale(1.0f, 1.0f, 1.0f);
			pGameObjPyramidWireframe->SetRotate(0.0f, 0.0f, 0.0f);
			pGameObjPyramidWireframe->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjPyramidConstColorWireframe = new GameObject(pGraphicsObjPyramidConstColorWireframe);
			//pGameObjPyramidConstColorWireframe->SetName("Pyramid Const Color Wireframe");
			//pGameObjPyramidConstColorWireframe->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjPyramidConstColorWireframe->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjPyramidConstColorWireframe->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjPyramidColorByVertexFill = new GameObject(pGraphicsObjPyramidFill);
			//pGameObjPyramidColorByVertexFill->SetName("Pyramid Color by Vertex Fill");
			//pGameObjPyramidColorByVertexFill->SetScale(1.0f, 1.0f, 1.0f);

			//GameObject* pGameObjPyramidFlatTextureDuckweed = new GameObject(pGraphicsObjPyramidFlatTextureDuckweed);
			//pGameObjPyramidFlatTextureDuckweed->SetName("Pyramid Flat Texture Duckweed");
			//pGameObjPyramidFlatTextureDuckweed->SetScale(1.0f, 1.0f, 1.0f);

			GameObjectMan::Add(pGameObjPyramidWireframe);
			//GameObjectMan::Add(pGameObjPyramidConstColorWireframe);
			//GameObjectMan::Add(pGameObjPyramidColorByVertexFill);
			//GameObjectMan::Add(pGameObjPyramidFlatTextureDuckweed);

			// Diamond
			//GameObject* pGameObjDiamondWireframe = new GameObject(pGraphicsObjDiamondWireframe);
			//pGameObjDiamondWireframe->SetName("Diamond Color by Vertex Wireframe");
			//pGameObjDiamondWireframe->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjDiamondWireframe->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjDiamondWireframe->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjDiamondConstColorWireframe = new GameObject(pGraphicsObjDiamondConstColorWireframe);
			//pGameObjDiamondConstColorWireframe->SetName("Diamond Const Color Wireframe");
			//pGameObjDiamondConstColorWireframe->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjDiamondConstColorWireframe->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjDiamondConstColorWireframe->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjDiamondColorByVertexFill = new GameObject(pGraphicsObjDiamondFill);
			//pGameObjDiamondColorByVertexFill->SetName("Diamond Color by Vertex Fill");
			//pGameObjDiamondColorByVertexFill->SetScale(1.0f, 1.0f, 1.0f);

			//GameObject* pGameObjDiamondFlatTextureDuckweed = new GameObject(pGraphicsObjDiamondFlatTextureDuckweed);
			//pGameObjDiamondFlatTextureDuckweed->SetName("Diamond Flat Texture Duckweed");
			//pGameObjDiamondFlatTextureDuckweed->SetScale(1.0f, 1.0f, 1.0f);

			//GameObjectMan::Add(pGameObjDiamondWireframe);
			//GameObjectMan::Add(pGameObjDiamondConstColorWireframe);
			//GameObjectMan::Add(pGameObjDiamondColorByVertexFill);
			//GameObjectMan::Add(pGameObjDiamondFlatTextureDuckweed);

			// Cross
			//GameObject* pGameObjCrossWireframe = new GameObject(pGraphicsObjCrossWireframe);
			//pGameObjCrossWireframe->SetName("Cross Color by Vertex Wireframe");
			//pGameObjCrossWireframe->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjCrossWireframe->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjCrossWireframe->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjCrossColorByVertexFill = new GameObject(pGraphicsObjCrossFill);
			//pGameObjCrossColorByVertexFill->SetName("Cross Color by Vertex Fill");
			//pGameObjCrossColorByVertexFill->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjCrossColorByVertexFill->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjCrossColorByVertexFill->SetTranslate(1.0f, 1.0f, 1.0f);

			//GameObject* pGameObjCrossFlatTextureDuckweed = new GameObject(pGraphicsObjCrossFlatTextureDuckweed);
			//pGameObjCrossFlatTextureDuckweed->SetName("Cross Flat Texture Duckweed");
			//pGameObjCrossFlatTextureDuckweed->SetScale(1.0f, 1.0f, 1.0f);

			//GameObjectMan::Add(pGameObjCrossWireframe);
			//GameObjectMan::Add(pGameObjCrossColorByVertexFill);
			//GameObjectMan::Add(pGameObjCrossFlatTextureDuckweed);

			// Cube
			//GameObject* pGameObjCubeWireframe = new GameObject(pGraphicsObjCubeWireframe);
			//pGameObjCubeWireframe->SetName("Cube Color by Vertex Wireframe");
			//pGameObjCubeWireframe->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjCubeWireframe->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjCubeWireframe->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjCubeConstColorWireframe = new GameObject(pGraphicsObjCubeConstColorWireframe);
			//pGameObjCubeConstColorWireframe->SetName("Cube Const Color Wireframe");
			//pGameObjCubeConstColorWireframe->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjCubeConstColorWireframe->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjCubeConstColorWireframe->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObject* pGameObjCubeConstColorFill = new GameObject(pGraphicsObjCubeConstColorFill);
			//pGameObjCubeConstColorFill->SetName("Cube Const Color Fill");
			//pGameObjCubeConstColorFill->SetScale(1.0f, 1.0f, 1.0f);
			//pGameObjCubeConstColorFill->SetRotate(0.0f, 0.0f, 0.0f);
			//pGameObjCubeConstColorFill->SetTranslate(0.0f, 0.0f, 0.0f);

			//GameObjectMan::Add(pGameObjCubeWireframe);
			//GameObjectMan::Add(pGameObjCubeConstColorWireframe);
			//GameObjectMan::Add(pGameObjCubeConstColorFill);
	}

	// squirrel for reset
	CameraNodeMan::Update();

	return true;
}

//-----------------------------------------------------------------------------
// Game::Update()
//      Called once per frame, update data, tranformations, etc
//      Use this function to control process order
//      Input, AI, Physics, Animation, and Graphics
//-----------------------------------------------------------------------------
void Game::Update(float)
{
	// ------------------------------------
	// Update the camera once per frame
	// ------------------------------------
	CameraNodeMan::Update();

	GameObjectMan::Update();
}

//-----------------------------------------------------------------------------
// Game::Render()
//		This function is called once per frame
//	    Use this for draw graphics to the screen.
//      Only do rendering here
//-----------------------------------------------------------------------------
void Game::Render()
{
	this->SetDefaultTargetMode();

	GameObjectMan::Draw();
}

//-----------------------------------------------------------------------------
// Game::UnLoadContent()
//       unload content (resources loaded above)
//       unload all content that was loaded before the Engine Loop started
//-----------------------------------------------------------------------------
void Game::UnloadContent()
{
	// Destroy in opposite order
	TextureObjectNodeMan::Destroy();
	GameObjectMan::Destroy();
	ShaderObjectNodeMan::Destroy();
	MeshNodeMan::Destroy();
	CameraNodeMan::Destroy();
	DirectXDeviceMan::Destroy();
}

//------------------------------------------------------------------
// Game::ClearBufferFunc()
// Allows user to change the way the clear buffer function works
// 
// Clear the color and depth buffers.
//------------------------------------------------------------------
void Game::ClearDepthStencilBuffer()
{
#ifdef _DEBUG
	const Vec4 ClearColor = Azul::Colors::LightGray;
#else
	const Vec4 ClearColor = Azul::Colors::Wheat;
#endif
	float clearDepth = 1.0f;
	uint8_t clearStencil = 0;
	g_d3dDeviceContext->ClearRenderTargetView(g_d3dRenderTargetView, (const float *)&ClearColor);
	g_d3dDeviceContext->ClearDepthStencilView(g_d3dDepthStencilView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, clearDepth, clearStencil);
}

// --- End of File ---

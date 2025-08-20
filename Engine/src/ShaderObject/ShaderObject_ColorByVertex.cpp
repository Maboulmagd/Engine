//--------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//--------------------------------------------------------------

#include "ShaderObject_ColorByVertex.h"
#include "Mesh.h"
#include "ShaderMappings.h"
#include "BufferCBV.h"
#include "DirectXDeviceMan.h"

// User generated headers... 
#include "ColorByVertex.Px.h"
#include "ColorByVertex.Vx.h"

D3D11_INPUT_ELEMENT_DESC ShaderObject_ColorByVertexDesc[] =
{
	{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, (uint32_t)VertexSlot::Position, offsetof(VertexPos,Position), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "COLOR"   , 0, DXGI_FORMAT_R32G32B32_FLOAT, (uint32_t)VertexSlot::Color, offsetof(VertexColor,Color),  D3D11_INPUT_PER_VERTEX_DATA, 0 }
};

ShaderObject_ColorByVertex::~ShaderObject_ColorByVertex()
{
}

ShaderObject_ColorByVertex::ShaderObject_ColorByVertex(ShaderObject_ColorByVertex::Name _name)
	: ShaderObject(_name),
	ConstantBuff_Projection{ sizeof(Mat4) },
	ConstantBuff_World{ sizeof(Mat4) },
	ConstantBuff_View{ sizeof(Mat4) },
	VertexShader{ sizeof(g_ColorByVertex_VxShader), (void*)g_ColorByVertex_VxShader },
	PixelShader{ sizeof(g_ColorByVertex_PxShader),(void*)g_ColorByVertex_PxShader },
	InputLayout{ sizeof(g_ColorByVertex_VxShader),(void*)g_ColorByVertex_VxShader,ShaderObject_ColorByVertexDesc,sizeof(ShaderObject_ColorByVertexDesc) }
{
}

void ShaderObject_ColorByVertex::ActivateShader()
{
	this->VertexShader.SetActive();
	this->InputLayout.SetActive();
	this->PixelShader.SetActive();
}

void ShaderObject_ColorByVertex::ActivateCBV()
{
	this->ConstantBuff_World.SetActive(ConstantBufferSlot::World);
	this->ConstantBuff_View.SetActive(ConstantBufferSlot::View);
	this->ConstantBuff_Projection.SetActive(ConstantBufferSlot::Projection);
}

void ShaderObject_ColorByVertex::TransferWorldViewProj(Camera* pCamera, Mat4* pWorld)
{
	assert(pCamera);
	assert(pWorld);

	this->ConstantBuff_World.Transfer(pWorld);
	this->ConstantBuff_View.Transfer(&pCamera->getViewMatrix());
	this->ConstantBuff_Projection.Transfer(&pCamera->getProjMatrix());
}

// --- End of File ---

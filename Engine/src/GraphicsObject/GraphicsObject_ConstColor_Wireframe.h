//----------------------------------------------------------------------------
// Copyright 2024, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------

#ifndef GRAPHICS_OBJECT_CONST_COLOR_WIREFRAME_H
#define GRAPHICS_OBJECT_CONST_COLOR_WIREFRAME_H

#include "GraphicsObject.h"
#include "TextureObject.h"

class GraphicsObject_ConstColor_Wireframe :public GraphicsObject
{
public:
	GraphicsObject_ConstColor_Wireframe(Mesh* mesh,
		ShaderObject* pShaderObj,
		Vec3& _pConstColor);

	GraphicsObject_ConstColor_Wireframe() = delete;
	GraphicsObject_ConstColor_Wireframe(const GraphicsObject_ConstColor_Wireframe&) = delete;
	GraphicsObject_ConstColor_Wireframe& operator = (const GraphicsObject_ConstColor_Wireframe&) = delete;
	virtual ~GraphicsObject_ConstColor_Wireframe();

	// Rendermaterial contract
	virtual void SetState() override;
	virtual void SetDataGPU() override;
	virtual void Draw() override;
	virtual void RestoreState() override;

	// data:  place uniform instancing here
	Vec3* poConstColor;

};
#endif


// --- End of File ---

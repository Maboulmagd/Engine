#ifndef GRAPHICS_OBJECT_CONST_COLOR_FILL_H
#define GRAPHICS_OBJECT_CONST_COLOR_FILL_H

#include "GraphicsObject.h"
#include "TextureObject.h"

class GraphicsObject_ConstColor_Fill :public GraphicsObject
{
public:
	GraphicsObject_ConstColor_Fill(Mesh* mesh,
		ShaderObject* pShaderObj,
		Vec3& _pConstColor);

	GraphicsObject_ConstColor_Fill() = delete;
	GraphicsObject_ConstColor_Fill(const GraphicsObject_ConstColor_Fill&) = delete;
	GraphicsObject_ConstColor_Fill& operator = (const GraphicsObject_ConstColor_Fill&) = delete;
	virtual ~GraphicsObject_ConstColor_Fill();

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

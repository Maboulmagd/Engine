#ifndef TEXTURE_OBJECT_BRICK_H
#define TEXTURE_OBJECT_BRICK_H

#include <d3d11.h>
#include "TextureObject.h"

class TextureObject_Brick : public TextureObject
{
public:
	TextureObject_Brick() = delete;
	TextureObject_Brick(const TextureObject_Brick&) = delete;
	TextureObject_Brick& operator = (const TextureObject_Brick&) = delete;
	virtual ~TextureObject_Brick();

	TextureObject_Brick(TextureObject_Brick::Name _name, LPCWSTR filepath, D3D11_FILTER filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR);

	virtual void ActivateTexture() override;

	// ---------------------------------------------
	// 	   Data:
	// ---------------------------------------------
	// TODO This is a candidate for a wrapper, would also get rid of the SafeReleases in the destructor
	ID3D11ShaderResourceView* poTextureRV;
	ID3D11SamplerState* poSampler;

};

#endif

// --- End of File ---

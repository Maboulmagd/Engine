#ifndef TEXTURE_OBJECT_ROCKS_H
#define TEXTURE_OBJECT_ROCKS_H

#include <d3d11.h>
#include "TextureObject.h"

class TextureObject_Rocks : public TextureObject
{
public:
	TextureObject_Rocks() = delete;
	TextureObject_Rocks(const TextureObject_Rocks&) = delete;
	TextureObject_Rocks& operator = (const TextureObject_Rocks&) = delete;
	virtual ~TextureObject_Rocks();

	TextureObject_Rocks(TextureObject_Rocks::Name _name, LPCWSTR filepath, D3D11_FILTER filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR);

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

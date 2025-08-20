#ifndef TEXTURE_OBJECT_STONE_H
#define TEXTURE_OBJECT_STONE_H

#include <d3d11.h>
#include "TextureObject.h"

class TextureObject_Stone : public TextureObject
{
public:
	TextureObject_Stone() = delete;
	TextureObject_Stone(const TextureObject_Stone&) = delete;
	TextureObject_Stone& operator = (const TextureObject_Stone&) = delete;
	virtual ~TextureObject_Stone();

	TextureObject_Stone(TextureObject_Stone::Name _name, LPCWSTR filepath, D3D11_FILTER filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR);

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

#ifndef TEXTURE_OBJECT_DUCKWEED_H
#define TEXTURE_OBJECT_DUCKWEED_H

#include <d3d11.h>
#include "TextureObject.h"

class TextureObject_Duckweed : public TextureObject
{
public:
	TextureObject_Duckweed() = delete;
	TextureObject_Duckweed(const TextureObject_Duckweed&) = delete;
	TextureObject_Duckweed& operator = (const TextureObject_Duckweed&) = delete;
	virtual ~TextureObject_Duckweed();

	TextureObject_Duckweed(TextureObject_Duckweed::Name _name, LPCWSTR filepath, D3D11_FILTER filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR);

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

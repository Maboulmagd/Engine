#include "TextureObject_Duckweed.h"

#include "StringThis.h"
#include "DirectXDeviceMan.h"

#include "DirectXTex.h"

TextureObject_Duckweed::~TextureObject_Duckweed()
{
	SafeRelease(poTextureRV);
	SafeRelease(poSampler);
}

TextureObject_Duckweed::TextureObject_Duckweed(TextureObject_Duckweed::Name _name, LPCWSTR filepath, D3D11_FILTER filter)
	: TextureObject(_name), poTextureRV(nullptr), poSampler(nullptr)
{
	DirectX::ScratchImage testTexture;
	HRESULT hr = LoadFromTGAFile(filepath, nullptr, testTexture);
	assert(SUCCEEDED(hr));

	CreateShaderResourceView(DirectXDeviceMan::GetDevice(),
		testTexture.GetImage(0, 0, 0),
		testTexture.GetImageCount(),
		testTexture.GetMetadata(),
		&poTextureRV);
	assert(this->poTextureRV);

	// Create the sample state
	D3D11_SAMPLER_DESC sampDesc;
	ZeroMemory(&sampDesc, sizeof(sampDesc));
	sampDesc.Filter = filter;
	sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	sampDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	sampDesc.MinLOD = 0;
	sampDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = DirectXDeviceMan::GetDevice()->CreateSamplerState(&sampDesc, &poSampler);
	assert(SUCCEEDED(hr));
	assert(this->poSampler);
}

void TextureObject_Duckweed::ActivateTexture()
{
	DirectXDeviceMan::GetContext()->PSSetShaderResources((uint32_t)ShaderResourceBufferSlot::TexA, 1, &poTextureRV);
	DirectXDeviceMan::GetContext()->PSSetSamplers((uint32_t)ShaderSamplerSlot::SampleA, 1, &poSampler);
}

// --- End of File ---

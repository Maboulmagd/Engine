#include "StringThis.h"

StringThis::StringThis(Mesh::Name status)
{
	switch (status)
	{
	case Mesh::Name::CUBE:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Mesh::CUBE));
		break;

	case Mesh::Name::PYRAMID:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Mesh::PYRAMID));
		break;

	case Mesh::Name::DIAMOND:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Mesh::DIAMOND));
		break;

	case Mesh::Name::CROSS:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Mesh::CROSS));
		break;

	case Mesh::Name::NOT_INITIALIZED:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Mesh::NOT_INITIALIZED));
		break;

	case Mesh::Name::NULL_MESH:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Mesh::NULL_MESH));
		break;

	default:
		assert(false);
	}
}

StringThis::StringThis(ShaderObject::Name status)
{
	switch (status)
	{
	case ShaderObject::Name::NullShader:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(ShaderObject::NullShader));
		break;

	case ShaderObject::Name::ColorByVertex:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(ShaderObject::ColorByVertex));
		break;

	case ShaderObject::Name::FlatTexture:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(ShaderObject::FlatTexture));
		break;

	case ShaderObject::Name::LightTexture:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(ShaderObject::LightTexture));
		break;

	case ShaderObject::Name::ConstColor:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(ShaderObject::ConstColor));
		break;

	case ShaderObject::Name::Uninitialized:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(ShaderObject::Uninitialized));
		break;

	default:
		assert(false);
	}
}

StringThis::StringThis(Camera::Name status)
{
	switch (status)
	{
	case Camera::Name::CameraNull:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Camera::CameraNull));
		break;

	case Camera::Name::CameraFront:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Camera::CameraFront));
		break;

	case Camera::Name::CameraTop:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Camera::CameraTop));
		break;

	case Camera::Name::CameraUnder:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Camera::CameraUnder));
		break;

	case Camera::Name::CameraBack:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(Camera::CameraBack));
		break;

	default:
		assert(false);
	}
}

StringThis::StringThis(TextureObject::Name status)
{
	switch (status)
	{
	case TextureObject::Name::NullTexture:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(TextureObject::NullShader));
		break;

	case TextureObject::Name::Duckweed:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(TextureObject::Duckweed));
		break;

	case TextureObject::Name::Brick:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(TextureObject::Brick));
		break;

	case TextureObject::Name::Stone:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(TextureObject::Stone));
		break;

	case TextureObject::Name::Rocks:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(TextureObject::Rocks));
		break;

	case TextureObject::Name::Uninitialized:
		strcpy_s(this->buffer, BUFFER_SIZE, STRING_ME(TextureObject::Uninitialized));
		break;

	default:
		assert(false);
	}
}

StringThis::operator char* ()
{
	return this->buffer;
}
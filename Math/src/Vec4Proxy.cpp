//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
	// Add Proxy here

	Vec4Proxy::Vec4Proxy(float x, float y, float z, float w) : x(x), y(y), z(z), w(w)
	{
	}

	Vec4Proxy::operator float() const
	{
		return Trig::sqrt(x * x + y * y + z * z + w * w);// Actual length conversion happens here, when we need the actual float
	}

	float Vec4Proxy::operator*(const Vec4Proxy& r) const
	{
		const float this_len = *this;
		const float r_len = r;

		return this_len * r_len;
	}

	bool Vec4Proxy::operator>(const Vec4Proxy& r) const
	{
		const float this_len = x * x + y * y + z * z + w * w;
		const float r_len = r.x * r.x + r.y * r.y + r.z * r.z + r.w * r.w;

		return this_len > r_len;
	}

	bool Vec4Proxy::operator<(const Vec4Proxy& r) const
	{
		const float this_len = x * x + y * y + z * z + w * w;
		const float r_len = r.x * r.x + r.y * r.y + r.z * r.z + r.w * r.w;

		return this_len < r_len;
	}

	bool Vec4Proxy::operator==(const Vec4Proxy& r) const
	{
		const float this_len = x * x + y * y + z * z + w * w;
		const float r_len = r.x * r.x + r.y * r.y + r.z * r.z + r.w * r.w;

		return this_len == r_len;
	}

	bool Vec4Proxy::operator>=(const Vec4Proxy& r) const
	{
		return (*this > r) || (*this == r);
	}

	bool Vec4Proxy::operator<=(const Vec4Proxy& r) const
	{
		return (*this < r) || (*this == r);
	}

	bool Vec4Proxy::operator!=(const Vec4Proxy& r) const
	{
		const float this_len = x * x + y * y + z * z + w * w;
		const float r_len = r.x * r.x + r.y * r.y + r.z * r.z + r.w * r.w;

		return this_len != r_len;
	}

}

//--- End of File ---

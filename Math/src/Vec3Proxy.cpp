//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
	// Add Proxy here

	Vec3Proxy::Vec3Proxy(float x, float y, float z) : x(x), y(y), z(z)
	{
	}

	Vec3Proxy::operator float() const
	{
		return Trig::sqrt(x*x + y*y + z*z);// Actual length conversion happens here, when we need the actual float
	}

	float Vec3Proxy::operator*(const Vec3Proxy& r) const
	{
		const float this_len = *this;
		const float r_len = r;

		return this_len * r_len;
	}

	bool Vec3Proxy::operator>(const Vec3Proxy& r) const
	{
		const float this_len = x * x + y * y + z * z;
		const float r_len = r.x * r.x + r.y * r.y + r.z * r.z;

		return this_len > r_len;
	}

	bool Vec3Proxy::operator<(const Vec3Proxy& r) const
	{
		const float this_len = x * x + y * y + z * z;
		const float r_len = r.x * r.x + r.y * r.y + r.z * r.z;

		return this_len < r_len;
	}

	bool Vec3Proxy::operator==(const Vec3Proxy& r) const
	{
		const float this_len = x*x + y*y + z*z;
		const float r_len = r.x*r.x + r.y*r.y + r.z*r.z;

		return this_len == r_len;
	}

	bool Vec3Proxy::operator>=(const Vec3Proxy& r) const
	{
		return (*this > r) || (*this == r);
	}

	bool Vec3Proxy::operator<=(const Vec3Proxy& r) const
	{
		return (*this < r) || (*this == r);
	}

	bool Vec3Proxy::operator!=(const Vec3Proxy& r) const
	{
		const float this_len = x * x + y * y + z * z;
		const float r_len = r.x * r.x + r.y * r.y + r.z * r.z;

		return this_len != r_len;
	}

}

//--- End of File ---

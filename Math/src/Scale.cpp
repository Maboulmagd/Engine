//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
	// Do your magic here

	Scale::Scale()
	{
		_v0 = Vec4(2.0f, 0.0f, 0.0f, 0.0f);
		_v1 = Vec4(0.0f, 3.0f, 0.0f, 0.0f);
		_v2 = Vec4(0.0f, 0.0f, 4.0f, 0.0f);
		_v3 = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
	}

	Scale::Scale(const float sx, const float sy, const float sz)
	{
		_m0 = sx;
		_m5 = sy;
		_m10 = sz;
		_m15 = 1.0f;
	}

	Scale::Scale(const Vec3& vScale)
	{
		_m0 = vScale.x();
		_m5 = vScale.y();
		_m10 = vScale.z();
		_m15 = 1.0f;
	}

	void Scale::set(const float sx, const float sy, const float sz)
	{
		_m0 = sx;
		_m5 = sy;
		_m10 = sz;
		_m15 = 1.0f;
	}

	void Scale::set(const Vec3& vScale)
	{
		_m0 = vScale.x();
		_m5 = vScale.y();
		_m10 = vScale.z();
		_m15 = 1.0f;
	}

}

// ---  End of File ---

//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
	// Do your magic here

	Trans::Trans()
	{
		_v0 = Vec4(1.0f, 0.0f, 0.0f, 0.0f);
		_v1 = Vec4(0.0f, 1.0f, 0.0f, 0.0f);
		_v2 = Vec4(0.0f, 0.0f, 1.0f, 0.0f);
		_v3 = Vec4(2.0f, 3.0f, 4.0f, 1.0f);
	}

	Trans::Trans(const float tx, const float ty, const float tz)
	{
		_m0 = 1.0f;
		_m5 = 1.0f;
		_m10 = 1.0f;

		_m12 = tx;
		_m13 = ty;
		_m14 = tz;
		_m15 = 1.0f;
	}

	Trans::Trans(const Vec3& vTrans)
	{
		_m0 = 1.0f;
		_m5 = 1.0f;
		_m10 = 1.0f;

		_v3.set(vTrans, 1.0f);
	}

	void Trans::set(const float tx, const float ty, const float tz)
	{
		_m0 = 1.0f;
		_m5 = 1.0f;
		_m10 = 1.0f;

		_m12 = tx;
		_m13 = ty;
		_m14 = tz;
		_m15 = 1.0f;
	}

	void Trans::set(const Vec3& vTrans)
	{
		_m0 = 1.0f;
		_m5 = 1.0f;
		_m10 = 1.0f;

		_v3.set(vTrans, 1.0f);
	}

}

// ---  End of File ---

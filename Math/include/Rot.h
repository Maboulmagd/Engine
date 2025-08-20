//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#ifndef ENGINE_MATH_ROT_4x4_H
#define ENGINE_MATH_ROT_4x4_H

#include "Mat4.h"

namespace Azul
{
	class Rot final : public Mat4
	{
	public:

		// Do your magic here

		// Big 4
		Rot();
		Rot &operator = (const Rot &A) = default;
		Rot(const Rot &tM) = default;
		~Rot() = default;

		// Big 6
		Rot(Rot &&) = default;
		Rot &operator = (Rot &&) = default;

		Rot(const Rot1 type, const float angle);
		Rot(const Rot3 mode, const float angle_x, const float angle_y, const float angle_z);
		Rot(const Axis mode, const Vec3 &vAxis, const float angle_radians);
		Rot(const Orient type, const Vec3 &dof, const Vec3 &up);

		void set(const Rot1 type, const float angle);
		void set(const Rot3 mode, const float angle_x, const float angle_y, const float angle_z);
		void set(const Axis mode, const Vec3 &vAxis, const float angle_radians);
		void set(const Orient type, const Vec3 &dof, const Vec3 &up);

	private:


	};
}

#endif

//--- End of File ---

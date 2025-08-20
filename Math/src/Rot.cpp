//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
	// Do your magic here



	Rot::Rot()
	{
	}

	Rot::Rot(const Rot1 type, const float angle)
	{
		const float cos_angle = Trig::cos(angle);
		const float sin_angle = Trig::sin(angle);

		switch (type) {
		case Rot1::X:
			_v0.set(1.0f, 0.0f, 0.0f, 0.0f);
			_v1.set(0.0f, cos_angle, sin_angle, 0.0f);
			_v2.set(0.0f, -sin_angle, cos_angle, 0.0f);
			_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
			break;
		case Rot1::Y:
			_v0.set(cos_angle, 0.0f, -sin_angle, 0.0f);
			_v1.set(0.0f, 1.0f, 0.0f, 0.0f);
			_v2.set(sin_angle, 0.0f, cos_angle, 0.0f);
			_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
			break;
		case Rot1::Z:
			_v0.set(cos_angle, sin_angle, 0.0f, 0.0f);
			_v1.set(-sin_angle, cos_angle, 0.0f, 0.0f);
			_v2.set(0.0f, 0.0f, 1.0f, 0.0f);
			_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
			break;
		default:
			assert(false);
		}
	}

	Rot::Rot(const Rot3 mode, const float angle_x, const float angle_y, const float angle_z)
	{
		Rot rotX(Rot1::X, angle_x);
		Rot rotY(Rot1::Y, angle_y);
		Rot rotZ(Rot1::Z, angle_z);

		switch (mode) {
		case Rot3::XYZ: {
			Mat4 combined = rotX * rotY * rotZ;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::XZY: {
			Mat4 combined = rotX * rotZ * rotY;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::YXZ: {
			Mat4 combined = rotY * rotX * rotZ;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::YZX: {
			Mat4 combined = rotY * rotZ * rotX;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::ZXY: {
			Mat4 combined = rotZ * rotX * rotY;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::ZYX: {
			Mat4 combined = rotZ * rotY * rotX;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		default:
			assert(false);
		}
	}

	Rot::Rot(const Axis mode, const Vec3& vAxis, const float angle_radians)
	{
		// Took this straight from the reference directory, don't understand what this really means/does.
		const float angle_a = 0.5f * angle_radians;
		float cos_a;
		float sin_a;

		Trig::cossin(cos_a, sin_a, angle_a);

		// Seems like this works regardless of Axis mode...? Just need to use the mode parameter to suppress the warning
		Vec3 qV = vAxis.getNorm();
		if (mode == Axis::UnitAxisAngle) {
			//qV = vAxis.getNorm();
		}
		else {
			//qV = vAxis;
		}

		qV *= sin_a;

		Vec4 Q;
		Q[x] = qV[x];
		Q[y] = qV[y];
		Q[z] = qV[z];
		Q[w] = cos_a;

		// this function has been transposed
		float x2, y2, z2;
		float xx, xy, xz;
		float yy, yz, zz;
		float wx, wy, wz;

		// ADD test to make sure that quat is normalized

		x2 = Q[x] + Q[x];
		y2 = Q[y] + Q[y];
		z2 = Q[z] + Q[z];

		xx = Q[x] * x2;
		xy = Q[x] * y2;
		xz = Q[x] * z2;

		yy = Q[y] * y2;
		yz = Q[y] * z2;
		zz = Q[z] * z2;

		wx = Q[w] * x2;
		wy = Q[w] * y2;
		wz = Q[w] * z2;

		_m0 = 1.0f - (yy + zz);
		_m1 = xy + wz;
		_m2 = xz - wy;
		_m3 = 0.0f;

		_m4 = xy - wz;
		_m5 = 1.0f - (xx + zz);
		_m6 = yz + wx;
		_m7 = 0.0f;

		_m8 = xz + wy;
		_m9 = yz - wx;
		_m10 = 1.0f - (xx + yy);
		_m11 = 0.0f;

		_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
	}

	Rot::Rot(const Orient type, const Vec3& dof, const Vec3& up)
	{
		// Took this straight from the reference directory, don't understand what this really means/does.

		/* make sure the DOF and VUP are not parallel */
		//MATHASSERT( gsVectDot(vect_dof, vect_vup) != 1.0f ); "gsMatDofOrient: vect_dof and vect_vup are parallel"));

		/* rz = vect_dof */
		const Vec3 rz = dof.getNorm();

		/* find rx */
		Vec3 rx = up.cross(rz);
		rx.norm();

		/* find ry */
		Vec3 ry = rz.cross(rx);
		ry.norm();

		Mat4::set(Vec4(rx, 0), Vec4(ry, 0), Vec4(rz, 0), Vec4(0.0f, 0.0f, 0.0f, 1.0f));

		_m3 = 0.0f;
		_m7 = 0.0f;
		_m11 = 0.0f;
		_m15 = 1.0f;

		// Just transpose, should do it by hand for efficiency
		if (type == Orient::WorldToLocal) {
			Mat4::T();
		}
	}

	void Rot::set(const Rot1 type, const float angle)
	{
		const float cos_angle = Trig::cos(angle);
		const float sin_angle = Trig::sin(angle);

		switch (type) {
		case Rot1::X:
			_v0.set(1.0f, 0.0f, 0.0f, 0.0f);
			_v1.set(0.0f, cos_angle, sin_angle, 0.0f);
			_v2.set(0.0f, -sin_angle, cos_angle, 0.0f);
			_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
			break;
		case Rot1::Y:
			_v0.set(cos_angle, 0.0f, -sin_angle, 0.0f);
			_v1.set(0.0f, 1.0f, 0.0f, 0.0f);
			_v2.set(sin_angle, 0.0f, cos_angle, 0.0f);
			_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
			break;
		case Rot1::Z:
			_v0.set(cos_angle, sin_angle, 0.0f, 0.0f);
			_v1.set(-sin_angle, cos_angle, 0.0f, 0.0f);
			_v2.set(0.0f, 0.0f, 1.0f, 0.0f);
			_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
			break;
		default:
			assert(false);
		}
	}

	void Rot::set(const Rot3 mode, const float angle_x, const float angle_y, const float angle_z)
	{
		Rot rotX(Rot1::X, angle_x);
		Rot rotY(Rot1::Y, angle_y);
		Rot rotZ(Rot1::Z, angle_z);

		switch (mode) {
		case Rot3::XYZ: {
			Mat4 combined = rotX * rotY * rotZ;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::XZY: {
			Mat4 combined = rotX * rotZ * rotY;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::YXZ: {
			Mat4 combined = rotY * rotX * rotZ;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::YZX: {
			Mat4 combined = rotY * rotZ * rotX;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::ZXY: {
			Mat4 combined = rotZ * rotX * rotY;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		case Rot3::ZYX: {
			Mat4 combined = rotZ * rotY * rotX;

			_v0.set(combined._v0);
			_v1.set(combined._v1);
			_v2.set(combined._v2);
			_v3.set(combined._v3);
			break;
		}
		default:
			assert(false);
		}
	}

	void Rot::set(const Axis mode, const Vec3& vAxis, const float angle_radians)
	{
		// Took this straight from the reference directory, don't understand what this really means/does.
		const float angle_a = 0.5f * angle_radians;
		float cos_a;
		float sin_a;

		Trig::cossin(cos_a, sin_a, angle_a);

		// Seems like this works regardless of Axis mode...? Just need to use the mode parameter to suppress the warning
		Vec3 qV = vAxis.getNorm();
		if (mode == Axis::UnitAxisAngle) {
			//qV = vAxis.getNorm();
		}
		else {
			//qV = vAxis;
		}

		qV *= sin_a;

		Vec4 Q;
		Q[x] = qV[x];
		Q[y] = qV[y];
		Q[z] = qV[z];
		Q[w] = cos_a;

		// this function has been transposed
		float x2, y2, z2;
		float xx, xy, xz;
		float yy, yz, zz;
		float wx, wy, wz;

		// ADD test to make sure that quat is normalized

		x2 = Q[x] + Q[x];
		y2 = Q[y] + Q[y];
		z2 = Q[z] + Q[z];

		xx = Q[x] * x2;
		xy = Q[x] * y2;
		xz = Q[x] * z2;

		yy = Q[y] * y2;
		yz = Q[y] * z2;
		zz = Q[z] * z2;

		wx = Q[w] * x2;
		wy = Q[w] * y2;
		wz = Q[w] * z2;

		_m0 = 1.0f - (yy + zz);
		_m1 = xy + wz;
		_m2 = xz - wy;
		_m3 = 0.0f;

		_m4 = xy - wz;
		_m5 = 1.0f - (xx + zz);
		_m6 = yz + wx;
		_m7 = 0.0f;

		_m8 = xz + wy;
		_m9 = yz - wx;
		_m10 = 1.0f - (xx + yy);
		_m11 = 0.0f;

		_v3.set(0.0f, 0.0f, 0.0f, 1.0f);
	}

	void Rot::set(const Orient type, const Vec3& dof, const Vec3& up)
	{
		// Took this straight from the reference directory, don't understand what this really means/does.

		/* make sure the DOF and VUP are not parallel */
		//MATHASSERT( gsVectDot(vect_dof, vect_vup) != 1.0f ); "gsMatDofOrient: vect_dof and vect_vup are parallel"));

		/* rz = vect_dof */
		const Vec3 rz = dof.getNorm();

		/* find rx */
		Vec3 rx = up.cross(rz);
		rx.norm();

		/* find ry */
		Vec3 ry = rz.cross(rx);
		ry.norm();

		Mat4::set(Vec4(rx, 0), Vec4(ry, 0), Vec4(rz, 0), Vec4(0.0f, 0.0f, 0.0f, 1.0f));
		_m3 = 0.0f;
		_m7 = 0.0f;
		_m11 = 0.0f;
		_m15 = 1.0f;

		// Just transpose, should do it by hand for efficiency
		if (type == Orient::WorldToLocal) {
			Mat4::T();
		}
	}


}

// ---  End of File ---

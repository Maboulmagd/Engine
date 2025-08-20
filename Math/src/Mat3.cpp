//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
	// Do your magic here

	Mat3::Mat3() : _m0(0.0f), _m1(0.0f), _m2(0.0f), _m4(0.0f), _m5(0.0f), _m6(0.0f), _m8(0.0f), _m9(0.0f), _m10(0.0f)
	{
	}

	Mat3& Mat3::operator=(const Mat3& A)
	{
		_m0 = A._m0;
		_m1 = A._m1;
		_m2 = A._m2;

		_m4 = A._m4;
		_m5 = A._m5;
		_m6 = A._m6;

		_m8 = A._m8;
		_m9 = A._m9;
		_m10 = A._m10;

		return *this;
	}

	Mat3::Mat3(const Mat3& tM)
	{
		_m0 = tM._m0;
		_m1 = tM._m1;
		_m2 = tM._m2;

		_m4 = tM._m4;
		_m5 = tM._m5;
		_m6 = tM._m6;

		_m8 = tM._m8;
		_m9 = tM._m9;
		_m10 = tM._m10;
	}

	Mat3::~Mat3()
	{
	}

	Mat3::Mat3(const Vec3& tV0, const Vec3& tV1, const Vec3& tV2)
	{
		_v0 = tV0;
		_v1 = tV1;
		_v2 = tV2;
	}

	Mat3::Mat3(const Mat4& m)
	{
		_m0 = m.m0();
		_m1 = m.m1();
		_m2 = m.m2();

		_m4 = m.m4();
		_m5 = m.m5();
		_m6 = m.m6();

		_m8 = m.m8();
		_m9 = m.m9();
		_m10 = m.m10();
	}

	Mat3::Mat3(const Special type)
	{
		switch (type) {
		case Special::Identity:
			_m0 = 1.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;

			_m4 = 0.0f;
			_m5 = 1.0f;
			_m6 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 1.0f;
			break;
		case Special::Zero:
			_m0 = 0.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;

			_m4 = 0.0f;
			_m5 = 0.0f;
			_m6 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 0.0f;
			break;
		default:
			assert(false);
		}
	}

	Vec3 Mat3::get(const Row3 type) const
	{
		Vec3 res;

		switch (type) {
		case Row3::i0:
			res.set(_m0, _m1, _m2);
			break;
		case Row3::i1:
			res.set(_m4, _m5, _m6);
			break;
		case Row3::i2:
			res.set(_m8, _m9, _m10);
			break;
		default:
			assert(false);
		}

		return res;
	}

	void Mat3::set(const Mat3& mIn)
	{
		_m0 = mIn._m0;
		_m1 = mIn._m1;
		_m2 = mIn._m2;

		_m4 = mIn._m4;
		_m5 = mIn._m5;
		_m6 = mIn._m6;

		_m8 = mIn._m8;
		_m9 = mIn._m9;
		_m10 = mIn._m10;
	}

	void Mat3::set(const Special type)
	{
		switch (type) {
		case Special::Identity:
			_m0 = 1.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;

			_m4 = 0.0f;
			_m5 = 1.0f;
			_m6 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 1.0f;
			break;
		case Special::Zero:
			_m0 = 0.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;

			_m4 = 0.0f;
			_m5 = 0.0f;
			_m6 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 0.0f;
			break;
		default:
			assert(false);
		}
	}

	void Mat3::set(const Row3 type, const Vec3& V)
	{
		switch (type) {
		case Row3::i0:
			_m0 = V._vx;
			_m1 = V._vy;
			_m2 = V._vz;
			break;
		case Row3::i1:
			_m4 = V._vx;
			_m5 = V._vy;
			_m6 = V._vz;
			break;
		case Row3::i2:
			_m8 = V._vx;
			_m9 = V._vy;
			_m10 = V._vz;
			break;
		default:
			assert(false);
		}
	}

	void Mat3::set(const Vec3& V0, const Vec3& V1, const Vec3& V2)
	{
		_m0 = V0._vx;
		_m1 = V0._vy;
		_m2 = V0._vz;

		_m4 = V1._vx;
		_m5 = V1._vy;
		_m6 = V1._vz;

		_m8 = V2._vx;
		_m9 = V2._vy;
		_m10 = V2._vz;
	}

	float& Mat3::operator[] (const enum m0_enum)
	{
		return _m0;
	}

	float& Mat3::operator[] (const enum m1_enum)
	{
		return _m1;
	}

	float& Mat3::operator[] (const enum m2_enum)
	{
		return _m2;
	}

	float& Mat3::operator[] (const enum m4_enum)
	{
		return _m4;
	}

	float& Mat3::operator[] (const enum m5_enum)
	{
		return _m5;
	}

	float& Mat3::operator[] (const enum m6_enum)
	{
		return _m6;
	}

	float& Mat3::operator[] (const enum m8_enum)
	{
		return _m8;
	}

	float& Mat3::operator[] (const enum m9_enum)
	{
		return _m9;
	}

	float& Mat3::operator[] (const enum m10_enum)
	{
		return _m10;
	}

	float Mat3::operator[](const m0_enum) const
	{
		return _m0;
	}

	float Mat3::operator[](const m1_enum) const
	{
		return _m1;
	}

	float Mat3::operator[](const m2_enum) const
	{
		return _m2;
	}

	float Mat3::operator[](const m4_enum) const
	{
		return _m4;
	}

	float Mat3::operator[](const m5_enum) const
	{
		return _m5;
	}

	float Mat3::operator[](const m6_enum) const
	{
		return _m6;
	}

	float Mat3::operator[](const m8_enum) const
	{
		return _m8;
	}

	float Mat3::operator[](const m9_enum) const
	{
		return _m9;
	}

	float Mat3::operator[](const m10_enum) const
	{
		return _m10;
	}

	void Mat3::m0(const float m0)
	{
		_m0 = m0;
	}

	void Mat3::m1(const float m1)
	{
		_m1 = m1;
	}

	void Mat3::m2(const float m2)
	{
		_m2 = m2;
	}

	void Mat3::m4(const float m4)
	{
		_m4 = m4;
	}

	void Mat3::m5(const float m5)
	{
		_m5 = m5;
	}

	void Mat3::m6(const float m6)
	{
		_m6 = m6;
	}

	void Mat3::m8(const float m8)
	{
		_m8 = m8;
	}

	void Mat3::m9(const float m9)
	{
		_m9 = m9;
	}

	void Mat3::m10(const float m10)
	{
		_m10 = m10;
	}

	float Mat3::m0() const
	{
		return _m0;
	}

	float Mat3::m1() const
	{
		return _m1;
	}

	float Mat3::m2() const
	{
		return _m2;
	}

	float Mat3::m4() const
	{
		return _m4;
	}

	float Mat3::m5() const
	{
		return _m5;
	}

	float Mat3::m6() const
	{
		return _m6;
	}

	float Mat3::m8() const
	{
		return _m8;
	}

	float Mat3::m9() const
	{
		return _m9;
	}

	float Mat3::m10() const
	{
		return _m10;
	}

	float Mat3::det() const
	{
		// Took this straight off the lecture slides, don't understand what this really means/does.
		const float a = (_m0 * _m5 * _m10) - (_m0 * _m6 * _m9);
		const float b = (_m1 * _m4 * _m10) - (_m1 * _m6 * _m8);
		const float c = (_m2 * _m4 * _m9) - (_m2 * _m5 * _m8);

		return a - b + c;
	}

	Mat3& Mat3::T(void)
	{
		// Took this straight off lecture slides, don't understand how this is useful.
		float temp = _m1;
		_m1 = _m4;
		_m4 = temp;

		temp = _m2;
		_m2 = _m8;
		_m8 = temp;

		temp = _m6;
		_m6 = _m9;
		_m9 = temp;

		return *this;
	}

	Mat3 Mat3::getT(void) const
	{
		Mat3 res = *this;

		float temp = _m1;
		res._m1 = _m4;
		res._m4 = temp;

		temp = _m2;
		res._m2 = _m8;
		res._m8 = temp;

		temp = _m6;
		res._m6 = _m9;
		res._m9 = temp;
		
		return res;
	}

	Mat3 Mat3::getInv(void) const
	{
		// Took this straight off lecture slides, don't understand what this really means/does.
		Vec3 row0(((_m5 * _m10) - (_m6 * _m9)), ((_m2 * _m9) - (_m1 * _m10)), ((_m1 * _m6) - (_m2 * _m5)));
		Vec3 row1(((_m6 * _m8) - (_m4 * _m10)), ((_m0 * _m10) - (_m2 * _m8)), ((_m2 * _m4) - (_m0 * _m6)));
		Vec3 row2(((_m4 * _m9) - (_m5 * _m8)), ((_m1 * _m8) - (_m0 * _m9)), ((_m0 * _m5) - (_m1 * _m4)));

		return (1 / det()) * Mat3(row0, row1, row2);
	}

	Mat3& Mat3::inv(void)
	{
		Vec3 row0(((_m5 * _m10) - (_m6 * _m9)), ((_m2 * _m9) - (_m1 * _m10)), ((_m1 * _m6) - (_m2 * _m5)));
		Vec3 row1(((_m6 * _m8) - (_m4 * _m10)), ((_m0 * _m10) - (_m2 * _m8)), ((_m2 * _m4) - (_m0 * _m6)));
		Vec3 row2(((_m4 * _m9) - (_m5 * _m8)), ((_m1 * _m8) - (_m0 * _m9)), ((_m0 * _m5) - (_m1 * _m4)));

		set(row0, row1, row2);

		*this *= 1 / det();
		
		return *this;
	}

	bool Mat3::isEqual(const Mat3& A, const float epsilon) const
	{
		Vec3 v = get(Row3::i0);
		bool res = v.isEqual(A.get(Row3::i0), epsilon);
		
		v = get(Row3::i1);
		res &= v.isEqual(A.get(Row3::i1), epsilon);

		v = get(Row3::i2);
		res &= v.isEqual(A.get(Row3::i2), epsilon);

		return res;
	}

	bool Mat3::isIdentity(const float epsilon) const
	{
		Vec3 v(1.0f, 0.0f, 0.0f);
		bool res = v.isEqual(get(Row3::i0), epsilon);
		
		v.set(0.0f, 1.0f, 0.0f);
		res &= v.isEqual(get(Row3::i1), epsilon);

		v.set(0.0f, 0.0f, 1.0f);
		res &= v.isEqual(get(Row3::i2), epsilon);

		return res;
	}

	Mat3 Mat3::operator+(void) const
	{
		return Mat3(get(Row3::i0), get(Row3::i1), get(Row3::i2));
	}

	Mat3 Mat3::operator+(const Mat3& A) const
	{
		return Mat3(get(Row3::i0) + A.get(Row3::i0), get(Row3::i1) + A.get(Row3::i1), get(Row3::i2) + A.get(Row3::i2));
	}

	Mat3& Mat3::operator+=(const Mat3& A)
	{
		set(get(Row3::i0) + A.get(Row3::i0), get(Row3::i1) + A.get(Row3::i1), get(Row3::i2) + A.get(Row3::i2));

		return *this;
	}

	Mat3 Mat3::operator-(void) const
	{
		return Mat3(-get(Row3::i0), -get(Row3::i1), -get(Row3::i2));
	}

	Mat3 Mat3::operator-(const Mat3& A) const
	{
		return Mat3(get(Row3::i0) - A.get(Row3::i0), get(Row3::i1) - A.get(Row3::i1), get(Row3::i2) - A.get(Row3::i2));
	}

	Mat3& Mat3::operator-=(const Mat3& A)
	{
		set(get(Row3::i0) - A.get(Row3::i0), get(Row3::i1) - A.get(Row3::i1), get(Row3::i2) - A.get(Row3::i2));

		return *this;
	}

	Mat3 Mat3::operator*(const float s) const
	{
		Vec3 v0(_v0);
		v0 *= s;

		Vec3 v1(_v1);
		v1 *= s;

		Vec3 v2(_v2);
		v2 *= s;

		return Mat3(v0, v1, v2);
	}

	Mat3& Mat3::operator*=(const float scale)
	{
		_v0 *= scale;
		_v1 *= scale;
		_v2 *= scale;

		return *this;
	}

	Mat3 Mat3::operator*(const Mat3& A) const
	{
		const float m0 = _m0 * A.m0() + _m1 * A.m4() + _m2 * A.m8();
		const float m1 = _m0 * A.m1() + _m1 * A.m5() + _m2 * A.m9();
		const float m2 = _m0 * A.m2() + _m1 * A.m6() + _m2 * A.m10();

		const float m4 = _m4 * A.m0() + _m5 * A.m4() + _m6 * A.m8();
		const float m5 = _m4 * A.m1() + _m5 * A.m5() + _m6 * A.m9();
		const float m6 = _m4 * A.m2() + _m5 * A.m6() + _m6 * A.m10();

		const float m8 = _m8 * A.m0() + _m9 * A.m4() + _m10 * A.m8();
		const float m9 = _m8 * A.m1() + _m9 * A.m5() + _m10 * A.m9();
		const float m10 = _m8 * A.m2() + _m9 * A.m6() + _m10 * A.m10();

		return Mat3(Vec3(m0, m1, m2), Vec3(m4, m5, m6), Vec3(m8, m9, m10));
	}

	Mat3& Mat3::operator*=(const Mat3& A)
	{
		const float m0 = _m0 * A.m0() + _m1 * A.m4() + _m2 * A.m8();
		const float m1 = _m0 * A.m1() + _m1 * A.m5() + _m2 * A.m9();
		const float m2 = _m0 * A.m2() + _m1 * A.m6() + _m2 * A.m10();

		const float m4 = _m4 * A.m0() + _m5 * A.m4() + _m6 * A.m8();
		const float m5 = _m4 * A.m1() + _m5 * A.m5() + _m6 * A.m9();
		const float m6 = _m4 * A.m2() + _m5 * A.m6() + _m6 * A.m10();

		const float m8 = _m8 * A.m0() + _m9 * A.m4() + _m10 * A.m8();
		const float m9 = _m8 * A.m1() + _m9 * A.m5() + _m10 * A.m9();
		const float m10 = _m8 * A.m2() + _m9 * A.m6() + _m10 * A.m10();

		set(Vec3(m0, m1, m2), Vec3(m4, m5, m6), Vec3(m8, m9, m10));

		return *this;
	}

	void Mat3::Print(const char* pName) const
	{
		Trace::out(pName);
	}

	Mat3 operator*(const float scale, const Mat3& A)
	{
		Vec3 v0(A._v0);
		v0 *= scale;

		Vec3 v1(A._v1);
		v1 *= scale;

		Vec3 v2(A._v2);
		v2 *= scale;

		return Mat3(v0, v1, v2);
	}

}

// ---  End of File ---

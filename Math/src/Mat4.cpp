//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
	// Do your magic here

	Mat4::Mat4() : _m0(0.0f), _m1(0.0f), _m2(0.0f), _m3(0.0f), _m4(0.0f), _m5(0.0f), _m6(0.0f), _m7(0.0f), _m8(0.0f), _m9(0.0f), _m10(0.0f), _m11(0.0f),
		_m12(0.0f), _m13(0.0f), _m14(0.0f), _m15(0.0f)
	{
	}

	Mat4& Mat4::operator=(const Mat4& A)
	{
		_m0 = A._m0;
		_m1 = A._m1;
		_m2 = A._m2;
		_m3 = A._m3;

		_m4 = A._m4;
		_m5 = A._m5;
		_m6 = A._m6;
		_m7 = A._m7;

		_m8 = A._m8;
		_m9 = A._m9;
		_m10 = A._m10;
		_m11 = A._m11;

		_m12 = A._m12;
		_m13 = A._m13;
		_m14 = A._m14;
		_m15 = A._m15;

		return *this;
	}

	Mat4::Mat4(const Mat4& tM)
	{
		_m0 = tM._m0;
		_m1 = tM._m1;
		_m2 = tM._m2;
		_m3 = tM._m3;

		_m4 = tM._m4;
		_m5 = tM._m5;
		_m6 = tM._m6;
		_m7 = tM._m7;

		_m8 = tM._m8;
		_m9 = tM._m9;
		_m10 = tM._m10;
		_m11 = tM._m11;

		_m12 = tM._m12;
		_m13 = tM._m13;
		_m14 = tM._m14;
		_m15 = tM._m15;
	}

	Mat4::~Mat4()
	{
	}

	Mat4::Mat4(const Vec4& tV0, const Vec4& tV1, const Vec4& tV2, const Vec4& tV3) : _v0(tV0), _v1(tV1), _v2(tV2), _v3(tV3)
	{
	}

	Mat4::Mat4(const Special type)
	{
		switch (type) {
		case Special::Identity:
			_m0 = 1.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;
			_m3 = 0.0f;

			_m4 = 0.0f;
			_m5 = 1.0f;
			_m6 = 0.0f;
			_m7 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 1.0f;
			_m11 = 0.0f;

			_m12 = 0.0f;
			_m13 = 0.0f;
			_m14 = 0.0f;
			_m15 = 1.0f;
			break;
		case Special::Zero:
			_m0 = 0.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;
			_m3 = 0.0f;

			_m4 = 0.0f;
			_m5 = 0.0f;
			_m6 = 0.0f;
			_m7 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 0.0f;
			_m11 = 0.0f;

			_m12 = 0.0f;
			_m13 = 0.0f;
			_m14 = 0.0f;
			_m15 = 0.0f;
			break;
		default:
			assert(false);
		}
	}

	void Mat4::set(const Mat4& mIn)
	{
		_m0 = mIn._m0;
		_m1 = mIn._m1;
		_m2 = mIn._m2;
		_m3 = mIn._m3;

		_m4 = mIn._m4;
		_m5 = mIn._m5;
		_m6 = mIn._m6;
		_m7 = mIn._m7;

		_m8 = mIn._m8;
		_m9 = mIn._m9;
		_m10 = mIn._m10;
		_m11 = mIn._m11;

		_m12 = mIn._m12;
		_m13 = mIn._m13;
		_m14 = mIn._m14;
		_m15 = mIn._m15;
	}

	void Mat4::set(const Vec4& V0, const Vec4& V1, const Vec4& V2, const Vec4& V3)
	{
		_m0 = V0._vx;
		_m1 = V0._vy;
		_m2 = V0._vz;
		_m3 = V0._vw;

		_m4 = V1._vx;
		_m5 = V1._vy;
		_m6 = V1._vz;
		_m7 = V1._vw;

		_m8 = V2._vx;
		_m9 = V2._vy;
		_m10 = V2._vz;
		_m11 = V2._vw;

		_m12 = V3._vx;
		_m13 = V3._vy;
		_m14 = V3._vz;
		_m15 = V3._vw;
	}

	void Mat4::set(const Special type)
	{
		switch (type) {
		case Special::Identity:
			_m0 = 1.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;
			_m3 = 0.0f;

			_m4 = 0.0f;
			_m5 = 1.0f;
			_m6 = 0.0f;
			_m7 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 1.0f;
			_m11 = 0.0f;

			_m12 = 0.0f;
			_m13 = 0.0f;
			_m14 = 0.0f;
			_m15 = 1.0f;
			break;
		case Special::Zero:
			_m0 = 0.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;
			_m3 = 0.0f;

			_m4 = 0.0f;
			_m5 = 0.0f;
			_m6 = 0.0f;
			_m7 = 0.0f;

			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 0.0f;
			_m11 = 0.0f;

			_m12 = 0.0f;
			_m13 = 0.0f;
			_m14 = 0.0f;
			_m15 = 0.0f;
			break;
		default:
			assert(false);
		}
	}

	void Mat4::set(const Row4 type, const Vec4& V)
	{
		switch (type) {
		case Row4::i0:
			_m0 = V._vx;
			_m1 = V._vy;
			_m2 = V._vz;
			_m3 = V._vw;
			break;
		case Row4::i1:
			_m4 = V._vx;
			_m5 = V._vy;
			_m6 = V._vz;
			_m7 = V._vw;
			break;
		case Row4::i2:
			_m8 = V._vx;
			_m9 = V._vy;
			_m10 = V._vz;
			_m11 = V._vw;
			break;
		case Row4::i3:
			_m12 = V._vx;
			_m13 = V._vy;
			_m14 = V._vz;
			_m15 = V._vw;
			break;
		default:
			assert(false);
		}
	}

	Vec4 Mat4::get(const Row4 type) const
	{
		Vec4 res;

		switch (type) {
		case Row4::i0:
			res.set(_m0, _m1, _m2, _m3);
			break;
		case Row4::i1:
			res.set(_m4, _m5, _m6, _m7);
			break;
		case Row4::i2:
			res.set(_m8, _m9, _m10, _m11);
			break;
		case Row4::i3:
			res.set(_m12, _m13, _m14, _m15);
			break;
		default:
			assert(false);
		}

		return res;
	}

	float& Mat4::operator[] (const enum m0_enum)
	{
		return _m0;
	}

	float& Mat4::operator[] (const enum m1_enum)
	{
		return _m1;
	}

	float& Mat4::operator[] (const enum m2_enum)
	{
		return _m2;
	}

	float& Mat4::operator[] (const enum m3_enum)
	{
		return _m3;
	}

	float& Mat4::operator[] (const enum m4_enum)
	{
		return _m4;
	}

	float& Mat4::operator[] (const enum m5_enum)
	{
		return _m5;
	}

	float& Mat4::operator[] (const enum m6_enum)
	{
		return _m6;
	}

	float& Mat4::operator[] (const enum m7_enum)
	{
		return _m7;
	}

	float& Mat4::operator[] (const enum m8_enum)
	{
		return _m8;
	}

	float& Mat4::operator[] (const enum m9_enum)
	{
		return _m9;
	}

	float& Mat4::operator[] (const enum m10_enum)
	{
		return _m10;
	}

	float& Mat4::operator[] (const enum m11_enum)
	{
		return _m11;
	}

	float& Mat4::operator[] (const enum m12_enum)
	{
		return _m12;
	}

	float& Mat4::operator[] (const enum m13_enum)
	{
		return _m13;
	}

	float& Mat4::operator[] (const enum m14_enum)
	{
		return _m14;
	}

	float& Mat4::operator[] (const enum m15_enum)
	{
		return _m15;
	}

	float Mat4::operator[](const m0_enum) const
	{
		return _m0;
	}

	float Mat4::operator[](const m1_enum) const
	{
		return _m1;
	}

	float Mat4::operator[](const m2_enum) const
	{
		return _m2;
	}

	float Mat4::operator[](const m3_enum) const
	{
		return _m3;
	}

	float Mat4::operator[](const m4_enum) const
	{
		return _m4;
	}

	float Mat4::operator[](const m5_enum) const
	{
		return _m5;
	}

	float Mat4::operator[](const m6_enum) const
	{
		return _m6;
	}

	float Mat4::operator[](const m7_enum) const
	{
		return _m7;
	}

	float Mat4::operator[](const m8_enum) const
	{
		return _m8;
	}

	float Mat4::operator[](const m9_enum) const
	{
		return _m9;
	}

	float Mat4::operator[](const m10_enum) const
	{
		return _m10;
	}

	float Mat4::operator[](const m11_enum) const
	{
		return _m11;
	}

	float Mat4::operator[](const m12_enum) const
	{
		return _m12;
	}

	float Mat4::operator[](const m13_enum) const
	{
		return _m13;
	}

	float Mat4::operator[](const m14_enum) const
	{
		return _m14;
	}

	float Mat4::operator[](const m15_enum) const
	{
		return _m15;
	}

	void Mat4::m0(const float m0)
	{
		_m0 = m0;
	}

	void Mat4::m1(const float m1)
	{
		_m1 = m1;
	}

	void Mat4::m2(const float m2)
	{
		_m2 = m2;
	}

	void Mat4::m3(const float m3)
	{
		_m3 = m3;
	}

	void Mat4::m4(const float m4)
	{
		_m4 = m4;
	}

	void Mat4::m5(const float m5)
	{
		_m5 = m5;
	}

	void Mat4::m6(const float m6)
	{
		_m6 = m6;
	}

	void Mat4::m7(const float m7)
	{
		_m7 = m7;
	}

	void Mat4::m8(const float m8)
	{
		_m8 = m8;
	}

	void Mat4::m9(const float m9)
	{
		_m9 = m9;
	}

	void Mat4::m10(const float m10)
	{
		_m10 = m10;
	}

	void Mat4::m11(const float m11)
	{
		_m11 = m11;
	}

	void Mat4::m12(const float m12)
	{
		_m12 = m12;
	}

	void Mat4::m13(const float m13)
	{
		_m13 = m13;
	}

	void Mat4::m14(const float m14)
	{
		_m14 = m14;
	}

	void Mat4::m15(const float m15)
	{
		_m15 = m15;
	}

	float Mat4::m0() const
	{
		return _m0;
	}

	float Mat4::m1() const
	{
		return _m1;
	}

	float Mat4::m2() const
	{
		return _m2;
	}

	float Mat4::m3() const
	{
		return _m3;
	}

	float Mat4::m4() const
	{
		return _m4;
	}

	float Mat4::m5() const
	{
		return _m5;
	}

	float Mat4::m6() const
	{
		return _m6;
	}

	float Mat4::m7() const
	{
		return _m7;
	}

	float Mat4::m8() const
	{
		return _m8;
	}

	float Mat4::m9() const
	{
		return _m9;
	}

	float Mat4::m10() const
	{
		return _m10;
	}

	float Mat4::m11() const
	{
		return _m11;
	}

	float Mat4::m12() const
	{
		return _m12;
	}

	float Mat4::m13() const
	{
		return _m13;
	}

	float Mat4::m14() const
	{
		return _m14;
	}

	float Mat4::m15() const
	{
		return _m15;
	}

	float Mat4::det() const
	{
		// Took this straight off the lecture slides, don't understand what this really means/does.
		const float a = _m0 * ((_m5 * ((_m10 * _m15) - (_m11 * _m14))) - (_m6 * ((_m9 * _m15) - (_m11 * _m13))) + (_m7 * ((_m9 * _m14) - (_m10 * _m13))) );
		const float b = _m1 * ((_m4 * ((_m10 * _m15) - (_m11 * _m14))) - (_m6 * ((_m8 * _m15) - (_m11 * _m12))) + (_m7 * ((_m8 * _m14) - (_m10 * _m12))));
		const float c = _m2 * ((_m4 * ((_m9 * _m15) - (_m11 * _m13))) - (_m5 * ((_m8 * _m15) - (_m11 * _m12))) + (_m7 * ((_m8 * _m13) - (_m9 * _m12))));
		const float d = _m3 * ((_m4 * ((_m9 * _m14) - (_m10 * _m13))) - (_m5 * ((_m8 * _m14) - (_m10 * _m12))) + (_m6 * ((_m8 * _m13) - (_m9 * _m12))));

		return a - b + c - d;
	}

	Mat4& Mat4::T(void)
	{
		// Took this straight off lecture slides, don't understand how this is useful.
		float temp = _m1;
		_m1 = _m4;
		_m4 = temp;

		temp = _m2;
		_m2 = _m8;
		_m8 = temp;

		temp = _m3;
		_m3 = _m12;
		_m12 = temp;

		temp = _m6;
		_m6 = _m9;
		_m9 = temp;

		temp = _m7;
		_m7 = _m13;
		_m13 = temp;

		temp = _m11;
		_m11 = _m14;
		_m14 = temp;

		return *this;
	}

	Mat4 Mat4::getT(void) const
	{
		Mat4 res = *this;

		float temp = _m1;
		res._m1 = _m4;
		res._m4 = temp;

		temp = _m2;
		res._m2 = _m8;
		res._m8 = temp;

		temp = _m3;
		res._m3 = _m12;
		res._m12 = temp;

		temp = _m6;
		res._m6 = _m9;
		res._m9 = temp;

		temp = _m7;
		res._m7 = _m13;
		res._m13 = temp;

		temp = _m11;
		res._m11 = _m14;
		res._m14 = temp;

		return res;
	}

	Mat4 Mat4::getInv(void) const
	{
		// Took this straight off lecture slides, don't understand what this really means/does.
		const float b00 = (_m6 * _m11 * _m13) - (_m7 * _m10 * _m13) + (_m7 * _m9 * _m14) - (_m5 * _m11 * _m14) - (_m6 * _m9 * _m15) + (_m5 * _m10 * _m15);
		const float b01 = (_m3 * _m10 * _m13) - (_m2 * _m11 * _m13) - (_m3 * _m9 * _m14) + (_m1 * _m11 * _m14) + (_m2 * _m9 * _m15) - (_m1 * _m10 * _m15);
		const float b02 = (_m2 * _m7 * _m13) - (_m3 * _m6 * _m13) + (_m3 * _m5 * _m14) - (_m1 * _m7 * _m14) - (_m2 * _m5 * _m15) + (_m1 * _m6 * _m15);
		const float b03 = (_m3 * _m6 * _m9) - (_m2 * _m7 * _m9) - (_m3 * _m5 * _m10) + (_m1 * _m7 * _m10) + (_m2 * _m5 * _m11) - (_m1 * _m6 * _m11);
	
		const float b10 = (_m7 * _m10 * _m12) - (_m6 * _m11 * _m12) - (_m7 * _m8 * _m14) + (_m4 * _m11 * _m14) + (_m6 * _m8 * _m15) - (_m4 * _m10 * _m15);
		const float b11 = (_m2 * _m11 * _m12) - (_m3 * _m10 * _m12) + (_m3 * _m8 * _m14) - (_m0 * _m11 * _m14) - (_m2 * _m8 * _m15) + (_m0 * _m10 * _m15);
		const float b12 = (_m3 * _m6 * _m12) - (_m2 * _m7 * _m12) - (_m3 * _m4 * _m14) + (_m0 * _m7 * _m14) + (_m2 * _m4 * _m15) - (_m0 * _m6 * _m15);
		const float b13 = (_m2 * _m7 * _m8) - (_m3 * _m6 * _m8) + (_m3 * _m4 * _m10) - (_m0 * _m7 * _m10) - (_m2 * _m4 * _m11) + (_m0 * _m6 * _m11);

		const float b20 = (_m5 * _m11 * _m12) - (_m7 * _m9 * _m12) + (_m7 * _m8 * _m13) - (_m4 * _m11 * _m13) - (_m5 * _m8 * _m15) + (_m4 * _m9 * _m15);
		const float b21 = (_m3 * _m9 * _m12) - (_m1 * _m11 * _m12) - (_m3 * _m8 * _m13) + (_m0 * _m11 * _m13) + (_m1 * _m8 * _m15) - (_m0 * _m9 * _m15);
		const float b22 = (_m1 * _m7 * _m12) - (_m3 * _m5 * _m12) + (_m3 * _m4 * _m13) - (_m0 * _m7 * _m13) - (_m1 * _m4 * _m15) + (_m0 * _m5 * _m15);
		const float b23 = (_m3 * _m5 * _m8) - (_m1 * _m7 * _m8) - (_m3 * _m4 * _m9) + (_m0 * _m7 * _m9) + (_m1 * _m4 * _m11) - (_m0 * _m5 * _m11);

		const float b30 = (_m6 * _m9 * _m12) - (_m5 * _m10 * _m12) - (_m6 * _m8 * _m13) + (_m4 * _m10 * _m13) + (_m5 * _m8 * _m14) - (_m4 * _m9 * _m14);
		const float b31 = (_m1 * _m10 * _m12) - (_m2 * _m9 * _m12) + (_m2 * _m8 * _m13) - (_m0 * _m10 * _m13) - (_m1 * _m8 * _m14) + (_m0 * _m9 * _m14);
		const float b32 = (_m2 * _m5 * _m12) - (_m1 * _m6 * _m12) - (_m2 * _m4 * _m13) + (_m0 * _m6 * _m13) + (_m1 * _m4 * _m14) - (_m0 * _m5 * _m14);
		const float b33 = (_m1 * _m6 * _m8) - (_m2 * _m5 * _m8) + (_m2 * _m4 * _m9) - (_m0 * _m6 * _m9) - (_m1 * _m4 * _m10) + (_m0 * _m5 * _m10);
		
		Vec4 row0(b00, b01, b02, b03);
		Vec4 row1(b10, b11, b12, b13);
		Vec4 row2(b20, b21, b22, b23);
		Vec4 row3(b30, b31, b32, b33);

		return (1 / det()) * Mat4(row0, row1, row2, row3);
	}

	Mat4& Mat4::inv(void)
	{
		const float b00 = (_m6 * _m11 * _m13) - (_m7 * _m10 * _m13) + (_m7 * _m9 * _m14) - (_m5 * _m11 * _m14) - (_m6 * _m9 * _m15) + (_m5 * _m10 * _m15);
		const float b01 = (_m3 * _m10 * _m13) - (_m2 * _m11 * _m13) - (_m3 * _m9 * _m14) + (_m1 * _m11 * _m14) + (_m2 * _m9 * _m15) - (_m1 * _m10 * _m15);
		const float b02 = (_m2 * _m7 * _m13) - (_m3 * _m6 * _m13) + (_m3 * _m5 * _m14) - (_m1 * _m7 * _m14) - (_m2 * _m5 * _m15) + (_m1 * _m6 * _m15);
		const float b03 = (_m3 * _m6 * _m9) - (_m2 * _m7 * _m9) - (_m3 * _m5 * _m10) + (_m1 * _m7 * _m10) + (_m2 * _m5 * _m11) - (_m1 * _m6 * _m11);

		const float b10 = (_m7 * _m10 * _m12) - (_m6 * _m11 * _m12) - (_m7 * _m8 * _m14) + (_m4 * _m11 * _m14) + (_m6 * _m8 * _m15) - (_m4 * _m10 * _m15);
		const float b11 = (_m2 * _m11 * _m12) - (_m3 * _m10 * _m12) + (_m3 * _m8 * _m14) - (_m0 * _m11 * _m14) - (_m2 * _m8 * _m15) + (_m0 * _m10 * _m15);
		const float b12 = (_m3 * _m6 * _m12) - (_m2 * _m7 * _m12) - (_m3 * _m4 * _m14) + (_m0 * _m7 * _m14) + (_m2 * _m4 * _m15) - (_m0 * _m6 * _m15);
		const float b13 = (_m2 * _m7 * _m8) - (_m3 * _m6 * _m8) + (_m3 * _m4 * _m10) - (_m0 * _m7 * _m10) - (_m2 * _m4 * _m11) + (_m0 * _m6 * _m11);

		const float b20 = (_m5 * _m11 * _m12) - (_m7 * _m9 * _m12) + (_m7 * _m8 * _m13) - (_m4 * _m11 * _m13) - (_m5 * _m8 * _m15) + (_m4 * _m9 * _m15);
		const float b21 = (_m3 * _m9 * _m12) - (_m1 * _m11 * _m12) - (_m3 * _m8 * _m13) + (_m0 * _m11 * _m13) + (_m1 * _m8 * _m15) - (_m0 * _m9 * _m15);
		const float b22 = (_m1 * _m7 * _m12) - (_m3 * _m5 * _m12) + (_m3 * _m4 * _m13) - (_m0 * _m7 * _m13) - (_m1 * _m4 * _m15) + (_m0 * _m5 * _m15);
		const float b23 = (_m3 * _m5 * _m8) - (_m1 * _m7 * _m8) - (_m3 * _m4 * _m9) + (_m0 * _m7 * _m9) + (_m1 * _m4 * _m11) - (_m0 * _m5 * _m11);

		const float b30 = (_m6 * _m9 * _m12) - (_m5 * _m10 * _m12) - (_m6 * _m8 * _m13) + (_m4 * _m10 * _m13) + (_m5 * _m8 * _m14) - (_m4 * _m9 * _m14);
		const float b31 = (_m1 * _m10 * _m12) - (_m2 * _m9 * _m12) + (_m2 * _m8 * _m13) - (_m0 * _m10 * _m13) - (_m1 * _m8 * _m14) + (_m0 * _m9 * _m14);
		const float b32 = (_m2 * _m5 * _m12) - (_m1 * _m6 * _m12) - (_m2 * _m4 * _m13) + (_m0 * _m6 * _m13) + (_m1 * _m4 * _m14) - (_m0 * _m5 * _m14);
		const float b33 = (_m1 * _m6 * _m8) - (_m2 * _m5 * _m8) + (_m2 * _m4 * _m9) - (_m0 * _m6 * _m9) - (_m1 * _m4 * _m10) + (_m0 * _m5 * _m10);

		set(Vec4(b00, b01, b02, b03), Vec4(b10, b11, b12, b13), Vec4(b20, b21, b22, b23), Vec4(b30, b31, b32, b33));

		return *this;
	}

	bool Mat4::isEqual(const Mat4& A, const float epsilon) const
	{
		Vec4 v = get(Row4::i0);
		bool res = v.isEqual(A.get(Row4::i0), epsilon);

		v = get(Row4::i1);
		res &= v.isEqual(A.get(Row4::i1), epsilon);

		v = get(Row4::i2);
		res &= v.isEqual(A.get(Row4::i2), epsilon);

		v = get(Row4::i3);
		res &= v.isEqual(A.get(Row4::i3), epsilon);

		return res;
	}

	bool Mat4::isIdentity(const float epsilon) const
	{
		Vec4 v(1.0f, 0.0f, 0.0f, 0.0f);
		bool res = v.isEqual(get(Row4::i0), epsilon);

		v.set(0.0f, 1.0f, 0.0f, 0.0f);
		res &= v.isEqual(get(Row4::i1), epsilon);

		v.set(0.0f, 0.0f, 1.0f, 0.0f);
		res &= v.isEqual(get(Row4::i2), epsilon);

		v.set(0.0f, 0.0f, 0.0f, 1.0f);
		res &= v.isEqual(get(Row4::i3), epsilon);

		return res;
	}

	//bool Mat4::isRotation(const float epsilon) const
	//{
	//	// I guess this is not checked for/used for now?
	//	return false;
	//}

	Mat4 Mat4::operator+(void) const
	{
		return Mat4(get(Row4::i0), get(Row4::i1), get(Row4::i2), get(Row4::i3));
	}

	Mat4 Mat4::operator+(const Mat4& A) const
	{
		return Mat4(get(Row4::i0) + A.get(Row4::i0), get(Row4::i1) + A.get(Row4::i1), get(Row4::i2) + A.get(Row4::i2), get(Row4::i3) + A.get(Row4::i3));
	}

	Mat4& Mat4::operator+=(const Mat4& A)
	{
		set(get(Row4::i0) + A.get(Row4::i0), get(Row4::i1) + A.get(Row4::i1), get(Row4::i2) + A.get(Row4::i2), get(Row4::i3) + A.get(Row4::i3));

		return *this;
	}

	Mat4 Mat4::operator-(void) const
	{
		return Mat4(-get(Row4::i0), -get(Row4::i1), -get(Row4::i2), -get(Row4::i3));
	}

	Mat4 Mat4::operator-(const Mat4& A) const
	{
		return Mat4(get(Row4::i0) - A.get(Row4::i0), get(Row4::i1) - A.get(Row4::i1), get(Row4::i2) - A.get(Row4::i2), get(Row4::i3) - A.get(Row4::i3));
	}

	Mat4& Mat4::operator-=(const Mat4& A)
	{
		set(get(Row4::i0) - A.get(Row4::i0), get(Row4::i1) - A.get(Row4::i1), get(Row4::i2) - A.get(Row4::i2), get(Row4::i3) - A.get(Row4::i3));

		return *this;
	}

	Mat4 Mat4::operator*(const float s) const
	{
		Vec4 v0(_v0);
		v0 *= s;

		Vec4 v1(_v1);
		v1 *= s;

		Vec4 v2(_v2);
		v2 *= s;

		Vec4 v3(_v3);
		v3 *= s;

		return Mat4(v0, v1, v2, v3);
	}

	Mat4& Mat4::operator*=(const float scale)
	{
		_v0 *= scale;
		_v1 *= scale;
		_v2 *= scale;
		_v3 *= scale;

		return *this;
	}

	Mat4 Mat4::operator*(const Mat4& A) const
	{
		const float m0 = _m0 * A.m0() + _m1 * A.m4() + _m2 * A.m8() + _m3 * A.m12();
		const float m1 = _m0 * A.m1() + _m1 * A.m5() + _m2 * A.m9() + _m3 * A.m13();
		const float m2 = _m0 * A.m2() + _m1 * A.m6() + _m2 * A.m10() + _m3 * A.m14();
		const float m3 = _m0 * A.m3() + _m1 * A.m7() + _m2 * A.m11() + _m3 * A.m15();

		const float m4 = _m4 * A.m0() + _m5 * A.m4() + _m6 * A.m8() + _m7 * A.m12();
		const float m5 = _m4 * A.m1() + _m5 * A.m5() + _m6 * A.m9() + _m7 * A.m13();
		const float m6 = _m4 * A.m2() + _m5 * A.m6() + _m6 * A.m10() + _m7 * A.m14();
		const float m7 = _m4 * A.m3() + _m5 * A.m7() + _m6 * A.m11() + _m7 * A.m15();

		const float m8 = _m8 * A.m0() + _m9 * A.m4() + _m10 * A.m8() + _m11 * A.m12();
		const float m9 = _m8 * A.m1() + _m9 * A.m5() + _m10 * A.m9() + _m11 * A.m13();
		const float m10 = _m8 * A.m2() + _m9 * A.m6() + _m10 * A.m10() + _m11 * A.m14();
		const float m11 = _m8 * A.m3() + _m9 * A.m7() + _m10 * A.m11() + _m11 * A.m15();

		const float m12 = _m12 * A.m0() + _m13 * A.m4() + _m14 * A.m8() + _m15 * A.m12();
		const float m13 = _m12 * A.m1() + _m13 * A.m5() + _m14 * A.m9() + _m15 * A.m13();
		const float m14 = _m12 * A.m2() + _m13 * A.m6() + _m14 * A.m10() + _m15 * A.m14();
		const float m15 = _m12 * A.m3() + _m13 * A.m7() + _m14 * A.m11() + _m15 * A.m15();

		return Mat4(Vec4(m0, m1, m2, m3), Vec4(m4, m5, m6, m7), Vec4(m8, m9, m10, m11), Vec4(m12, m13, m14, m15));
	}

	Mat4& Mat4::operator*=(const Mat4& A)
	{
		const float m0 = _m0 * A.m0() + _m1 * A.m4() + _m2 * A.m8() + _m3 * A.m12();
		const float m1 = _m0 * A.m1() + _m1 * A.m5() + _m2 * A.m9() + _m3 * A.m13();
		const float m2 = _m0 * A.m2() + _m1 * A.m6() + _m2 * A.m10() + _m3 * A.m14();
		const float m3 = _m0 * A.m3() + _m1 * A.m7() + _m2 * A.m11() + _m3 * A.m15();

		const float m4 = _m4 * A.m0() + _m5 * A.m4() + _m6 * A.m8() + _m7 * A.m12();
		const float m5 = _m4 * A.m1() + _m5 * A.m5() + _m6 * A.m9() + _m7 * A.m13();
		const float m6 = _m4 * A.m2() + _m5 * A.m6() + _m6 * A.m10() + _m7 * A.m14();
		const float m7 = _m4 * A.m3() + _m5 * A.m7() + _m6 * A.m11() + _m7 * A.m15();

		const float m8 = _m8 * A.m0() + _m9 * A.m4() + _m10 * A.m8() + _m11 * A.m12();
		const float m9 = _m8 * A.m1() + _m9 * A.m5() + _m10 * A.m9() + _m11 * A.m13();
		const float m10 = _m8 * A.m2() + _m9 * A.m6() + _m10 * A.m10() + _m11 * A.m14();
		const float m11 = _m8 * A.m3() + _m9 * A.m7() + _m10 * A.m11() + _m11 * A.m15();

		const float m12 = _m12 * A.m0() + _m13 * A.m4() + _m14 * A.m8() + _m15 * A.m12();
		const float m13 = _m12 * A.m1() + _m13 * A.m5() + _m14 * A.m9() + _m15 * A.m13();
		const float m14 = _m12 * A.m2() + _m13 * A.m6() + _m14 * A.m10() + _m15 * A.m14();
		const float m15 = _m12 * A.m3() + _m13 * A.m7() + _m14 * A.m11() + _m15 * A.m15();

		set(Vec4(m0, m1, m2, m3), Vec4(m4, m5, m6, m7), Vec4(m8, m9, m10, m11), Vec4(m12, m13, m14, m15));

		return *this;
	}

	void Mat4::Print(const char* pName) const
	{
		Trace::out(pName);
	}

	Mat4 operator*(const float scale, const Mat4& A)
	{
		Vec4 v0(A._v0);
		v0 *= scale;

		Vec4 v1(A._v1);
		v1 *= scale;

		Vec4 v2(A._v2);
		v2 *= scale;

		Vec4 v3(A._v3);
		v3 *= scale;

		return Mat4(v0, v1, v2, v3);
	}

}

// ---  End of File ---

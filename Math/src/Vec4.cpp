//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
    // Do your magic here

    Vec4::Vec4() : _vx(0.0f), _vy(0.0f), _vz(0.0f), _vw(0.0f)
    {
    }

    Vec4::Vec4(const Vec4& inV)
    {
        _vx = inV._vx;
        _vy = inV._vy;
        _vz = inV._vz;
        _vw = inV._vw;
    }

    Vec4& Vec4::operator=(const Vec4& v)
    {
        _vx = v._vx;
        _vy = v._vy;
        _vz = v._vz;
        _vw = v._vw;

        return *this;
    }

    Vec4::~Vec4()
    {
    }

    Vec4::Vec4(const float in_x, const float in_y, const float in_z, const float in_w) : _vx(in_x), _vy(in_y), _vz(in_z), _vw(in_w)
    {
    }

    Vec4::Vec4(const Vec3& v, const float w) : _vx(v._vx), _vy(v._vy), _vz(v._vz), _vw(w)
    {
    }

    Vec4& Vec4::operator=(const Vec3& v)
    {
        _vx = v._vx;
        _vy = v._vy;
        _vz = v._vz;

        return *this;
    }

    float& Vec4::operator[] (const enum x_enum)
    {
        return _vx;
    }

    float& Vec4::operator[] (const enum y_enum)
    {
        return _vy;
    }

    float& Vec4::operator[] (const enum z_enum)
    {
        return _vz;
    }

    float& Vec4::operator[] (const enum w_enum)
    {
        return _vw;
    }

    float Vec4::operator[](const x_enum) const
    {
        return _vx;
    }

    float Vec4::operator[](const y_enum) const
    {
        return _vy;
    }

    float Vec4::operator[](const z_enum) const
    {
        return _vz;
    }

    float Vec4::operator[](const w_enum) const
    {
        return _vw;
    }

    void Vec4::x(const float x)
    {
        _vx = x;
    }

    void Vec4::y(const float y)
    {
        _vy = y;
    }

    void Vec4::z(const float z)
    {
        _vz = z;
    }

    void Vec4::w(const float w)
    {
        _vw = w;
    }

    float Vec4::x() const
    {
        return _vx;
    }

    float Vec4::y() const
    {
        return _vy;
    }

    float Vec4::z() const
    {
        return _vz;
    }

    float Vec4::w() const
    {
        return _vw;
    }

    Vec4 Vec4::operator+(void) const
    {
        return Vec4(_vx, _vy, _vz, _vw);
    }

    Vec4 Vec4::operator+(const Vec4& inV) const
    {
        return Vec4(_vx + inV._vx, _vy + inV._vy, _vz + inV._vz, _vw + inV._vw);
    }

    Vec4& Vec4::operator+=(const Vec4& inV)
    {
        x(_vx + inV._vx);
        y(_vy + inV._vy);
        z(_vz + inV._vz);
        w(_vw + inV._vw);

        return *this;
    }

    Vec4 Vec4::operator-(const Vec4& inV) const
    {
        return Vec4(_vx - inV._vx, _vy - inV._vy, _vz - inV._vz, _vw - inV._vw);
    }

    Vec4& Vec4::operator-=(const Vec4& inV)
    {
        x(_vx - inV._vx);
        y(_vy - inV._vy);
        z(_vz - inV._vz);
        w(_vw - inV._vw);

        return *this;
    }

    Vec4 Vec4::operator-(void) const
    {
        return Vec4(-_vx, -_vy, -_vz, -_vw);
    }

    Vec4 Vec4::operator*(const float scale) const
    {
        return Vec4(_vx * scale, _vy * scale, _vz * scale, _vw * scale);
    }

    Vec4& Vec4::operator*=(const float scale)
    {
        x(_vx * scale);
        y(_vy * scale);
        z(_vz * scale);
        w(_vw * scale);

        return *this;
    }

    Vec4 Vec4::operator*(const Mat4& m) const
    {
        const float new_x = _vx * m.m0() + _vy * m.m4() + _vz * m.m8() + _vw * m.m12();
        const float new_y = _vx * m.m1() + _vy * m.m5() + _vz * m.m9() + _vw * m.m13();
        const float new_z = _vx * m.m2() + _vy * m.m6() + _vz * m.m10() + _vw * m.m14();
        const float new_w = _vx * m.m3() + _vy * m.m7() + _vz * m.m11() + _vw * m.m15();

        return Vec4(new_x, new_y, new_z, new_w);
    }

    Vec4& Vec4::operator*=(const Mat4& m)
    {
        // TODO: insert return statement here
        const float new_x = _vx * m.m0() + _vy * m.m4() + _vz * m.m8() + _vw * m.m12();
        const float new_y = _vx * m.m1() + _vy * m.m5() + _vz * m.m9() + _vw * m.m13();
        const float new_z = _vx * m.m2() + _vy * m.m6() + _vz * m.m10() + _vw * m.m14();
        const float new_w = _vx * m.m3() + _vy * m.m7() + _vz * m.m11() + _vw * m.m15();

        set(new_x, new_y, new_z, new_w);

        return *this;
    }

    Vec4& Vec4::norm(void)
    {
        const float length = len();

        x(_vx / length);
        y(_vy / length);
        z(_vz / length);
        w(_vw / length);

        return *this;
    }

    Vec4 Vec4::getNorm(void) const
    {
        const float length = len();

        return Vec4(_vx / length, _vy / length, _vz / length, _vw / length);
    }

    float Vec4::dot(const Vec4& vIn) const
    {
        // let's do this without any trig
        return _vx * vIn._vx + _vy * vIn._vy + _vz * vIn._vz + _vw * vIn._vw;
    }

    Vec4Proxy Vec4::len() const
    {
        return Vec4Proxy(_vx, _vy, _vz, _vw);
    }

    void Vec4::set(const float inX, const float inY, const float inZ, const float inW)
    {
        _vx = inX;
        _vy = inY;
        _vz = inZ;
        _vw = inW;
    }

    void Vec4::set(const Vec4& A)
    {
        _vx = A._vx;
        _vy = A._vy;
        _vz = A._vz;
        _vw = A._vw;
    }

    void Vec4::set(const Vec3& v, const float w)
    {
        _vx = v._vx;
        _vy = v._vy;
        _vz = v._vz;
        _vw = w;
    }

    bool Vec4::isEqual(const Vec4& v, const float epsilon) const
    {
        return Util::isEqual(_vx, v._vx, epsilon) && Util::isEqual(_vy, v._vy, epsilon) && Util::isEqual(_vz, v._vz, epsilon) && Util::isEqual(_vw, v._vw, epsilon);
    }

    bool Vec4::isZero(const float epsilon) const
    {
        return Util::isZero(_vx, epsilon) && Util::isZero(_vy, epsilon) && Util::isZero(_vz, epsilon) && Util::isZero(_vw, epsilon);
    }

    void Vec4::Print(const char* pName) const
    {
        Trace::out(pName);
    }

    Vec4 operator*(const float scale, const Vec4& inV)
    {
        return Vec4(inV._vx * scale, inV._vy * scale, inV._vz * scale, inV._vw * scale);
    }

}

//--- End of File ---

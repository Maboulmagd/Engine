//-----------------------------------------------------------------------------
// Copyright 2023, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace Azul
{
    // Do your magic here

    Vec3::Vec3() : _vx(0.0f), _vy(0.0f), _vz(0.0f)
    {
    }

    Vec3::Vec3(const Vec3& inV)
    {
        _vx = inV._vx;
        _vy = inV._vy;
        _vz = inV._vz;
    }

    Vec3& Vec3::operator=(const Vec3& v)
    {
        _vx = v._vx;
        _vy = v._vy;
        _vz = v._vz;

        return *this;
    }

    Vec3::~Vec3()
    {
    }

    Vec3::Vec3(const float in_x, const float in_y, const float in_z)
    {
        _vx = in_x;
        _vy = in_y;
        _vz = in_z;
    }

    Vec3::Vec3(const Vec4& v)
    {
        _vx = v._vx;
        _vy = v._vy;
        _vz = v._vz;
    }

    Vec3& Vec3::operator=(const Vec4& v)
    {
        _vx = v._vx;
        _vy = v._vy;
        _vz = v._vz;

        return *this;
    }

    float& Vec3::operator[] (const enum x_enum) {
        return _vx;
    }

    float& Vec3::operator[](const y_enum)
    {
        return _vy;
    }

    float& Vec3::operator[](const z_enum)
    {
        return _vz;
    }

    float Vec3::operator[](const x_enum) const
    {
        return _vx;
    }

    float Vec3::operator[](const y_enum) const
    {
        return _vy;
    }

    float Vec3::operator[](const z_enum) const
    {
        return _vz;
    }

    void Vec3::x(const float x)
    {
        _vx = x;
    }

    void Vec3::y(const float y)
    {
        _vy = y;
    }

    void Vec3::z(const float z)
    {
        _vz = z;
    }

    float Vec3::x() const
    {
        return _vx;
    }

    float Vec3::y() const
    {
        return _vy;
    }

    float Vec3::z() const
    {
        return _vz;
    }

    Vec3 Vec3::operator+(void) const
    {
        return Vec3(_vx, _vy, _vz);
    }

    Vec3 Vec3::operator+(const Vec3& inV) const
    {
        return Vec3(_vx + inV._vx, _vy + inV._vy, _vz + inV._vz);
    }

    Vec3& Vec3::operator+=(const Vec3& inV)
    {
        x(_vx + inV._vx);
        y(_vy + inV._vy);
        z(_vz + inV._vz);

        return *this;
    }

    Vec3 Vec3::operator-(const Vec3& inV) const
    {
        return Vec3(_vx - inV._vx, _vy - inV._vy, _vz - inV._vz);
    }

    Vec3& Vec3::operator-=(const Vec3& inV)
    {
        x(_vx - inV._vx);
        y(_vy - inV._vy);
        z(_vz - inV._vz);

        return *this;
    }

    Vec3 Vec3::operator-(void) const
    {
        return Vec3(-_vx, -_vy, -_vz);
    }

    Vec3 Vec3::operator*(const float scale) const
    {
        return Vec3(_vx * scale, _vy * scale, _vz * scale);
    }

    Vec3& Vec3::operator*=(const float scale)
    {
        x(_vx * scale);
        y(_vy * scale);
        z(_vz * scale);

        return *this;
    }

    Vec3 Vec3::operator*(const Mat3& m) const
    {
        const float new_x = _vx * m.m0() + _vy * m.m4() + _vz * m.m8();
        const float new_y = _vx * m.m1() + _vy * m.m5() + _vz * m.m9();
        const float new_z = _vx * m.m2() + _vy * m.m6() + _vz * m.m10();

        return Vec3(new_x, new_y, new_z);
    }

    Vec3& Vec3::operator*=(const Mat3& m)
    {
        const float new_x = _vx * m.m0() + _vy * m.m4() + _vz * m.m8();
        const float new_y = _vx * m.m1() + _vy * m.m5() + _vz * m.m9();
        const float new_z = _vx * m.m2() + _vy * m.m6() + _vz * m.m10();

        set(new_x, new_y, new_z);

        return *this;
    }

    Vec3& Vec3::norm(void)
    {
        const float length = len();

        x(_vx / length);
        y(_vy / length);
        z(_vz / length);

        return *this;
    }

    Vec3 Vec3::getNorm(void) const
    {
        const float length = len();

        return Vec3(_vx / length, _vy / length, _vz / length);
    }

    float Vec3::dot(const Vec3& vIn) const
    {
        // let's do this without any trig
        return _vx * vIn._vx + _vy * vIn._vy + _vz * vIn._vz;
    }

    Vec3 Vec3::cross(const Vec3& vIn) const
    {
        return Vec3(_vy * vIn._vz - _vz * vIn._vy, _vz * vIn._vx - _vx * vIn._vz, _vx * vIn._vy - _vy * vIn._vx);
    }

    Vec3Proxy Vec3::len(void) const
    {
        return Vec3Proxy(_vx, _vy, _vz);
    }

    float Vec3::getAngle(const Vec3& vIn) const
    {
        // We know that the dp = |A| . |B| . cos(angle between A and B)
        // We also know that to compute dp without trig, we have that in dot function, so dot function should = our dp formula right above
        const float dp = dot(vIn);
        const float this_len = len();
        const float in_len = vIn.len();

        return Trig::acos(dp / (this_len * in_len));// To get actual angle value, use acos
    }

    void Vec3::set(const float inX, const float inY, const float inZ)
    {
        _vx = inX;
        _vy = inY;
        _vz = inZ;
    }

    void Vec3::set(const Vec3& A)
    {
        _vx = A._vx;
        _vy = A._vy;
        _vz = A._vz;
    }

    void Vec3::set(const Vec4& A)
    {
        _vx = A._vx;
        _vy = A._vy;
        _vz = A._vz;
    }

    bool Vec3::isEqual(const Vec3& v, const float epsilon) const
    {
        return Util::isEqual(_vx, v._vx, epsilon) && Util::isEqual(_vy, v._vy, epsilon) && Util::isEqual(_vz, v._vz, epsilon);
    }

    bool Vec3::isZero(const float epsilon) const
    {
        return Util::isZero(_vx, epsilon) && Util::isZero(_vy, epsilon) && Util::isZero(_vz, epsilon);
    }

    void Vec3::Print(const char* pName) const
    {
        Trace::out(pName);
    }

    Vec3 operator*(const float scale, const Vec3& inV)
    {
        return Vec3(inV._vx * scale, inV._vy * scale, inV._vz * scale);
    }

}

//--- End of File ---

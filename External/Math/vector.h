#pragma once
#include <math.h>
#include <iostream>




class Vector2
{
public:
	Vector2()
	{
		memset(this, 0, sizeof(this));
	}

	Vector2(float x, float y)
		: _x(x)
		, _y(y)
	{
	}

	float _x;
	float _y;
};



class Vector3
{
public:
	Vector3() : x(0.f), y(0.f), z(0.f)
	{

	}

	Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z)
	{

	}
	~Vector3()
	{

	}

	float x;
	float y;
	float z;

	inline float Distance(Vector3 v)
	{
		return float(sqrtf(powf(v.x - x, 2.0) + powf(v.y - y, 2.0) + powf(v.z - z, 2.0)));
	}


	inline float Dot(Vector3 v)
	{
		return x * v.x + y * v.y + z * v.z;
	}


	float dot(const Vector3& other) const
	{
		return this->x * other.x + this->y * other.y + this->z * other.z;
	}
	float Size() const { return sqrtf(x * x + y * y + z * z); }


	void normalize() {
		float length = std::sqrt(x * x + y * y + z * z);
		if (length > 0.0001f) {
			x /= length;
			y /= length;
			z /= length;
		}
	}

	// Cross product of two vectors
	static Vector3 cross(const Vector3& v1, const Vector3& v2) {
		return Vector3(
			v1.y * v2.z - v1.z * v2.y,
			v1.z * v2.x - v1.x * v2.z,
			v1.x * v2.y - v1.y * v2.x
		);
	}


	Vector3 operator+(Vector3 v)
	{
		return Vector3(x + v.x, y + v.y, z + v.z);
	}

	Vector3 operator-(const Vector3& rhs) const
	{
		return Vector3(
			x - rhs.x,
			y - rhs.y,
			z - rhs.z
		);
	}

	Vector3 operator*(float number) const {
		return Vector3(x * number, y * number, z * number);
	}

	bool operator==(const Vector3& other) const {
		return x == other.x && y == other.y && z == other.z;
	}

	float operator|(const Vector3& V) const {
		return x * V.x + y * V.y + z * V.z;
	}
	Vector3 operator/(float number) const {
		return Vector3(x / number, y / number, z / number);
	}

	Vector3 unit() const {
		float mult = (1.f / Size());
		return Vector3(x * mult, y * mult, z * mult);
	}

};



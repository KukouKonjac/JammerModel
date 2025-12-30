#pragma once

#include <cmath>

struct vector3
{
	double x, y, z;
	vector3() = default;
	vector3(double x, double y, double z) :x(x), y(y), z(z) {};
	vector3(const vector3& v) :x(v.x), y(v.y), z(v.z) {};
	void operator=(const vector3& v) {
		x = v.x;
		y = v.y;
		z = v.z;
	}
	vector3 operator+(const vector3& v) const {
		return vector3(x + v.x, y + v.y, z + v.z);
	};
	vector3 operator-(const vector3& v) const {
		return vector3(x - v.x, y - v.y, z - v.z);
	};
	vector3 operator*(double f) const {
		return vector3(x * f, y * f, z * f);
	};
	void operator+=(const vector3& v) {
		x += v.x;
		y += v.y;
		z += v.z;
	};
	void operator-=(const vector3& v) {
		x -= v.x;
		y -= v.y;
		z -= v.z;
	};
	void operator*=(double f) {
		x *= f;
		y *= f;
		z *= f;
	};
	double dot(const vector3& v) const {
		return x * v.x + y * v.y + z * v.z;
	};
	vector3 cross(const vector3& v) const {
		return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
	};

	struct quaternion
	{
		double w, x, y, z;
		quaternion() = default;
		quaternion(double w, double x, double y, double z) :w(w), x(x), y(y), z(z) {};
		quaternion(const quaternion& q) :w(q.w), x(q.x), y(q.y), z(q.z) {};
		void operator=(const quaternion& q) {
			w = q.w;
			x = q.x;
			y = q.y;
			z = q.z;
		}
		quaternion operator+(const quaternion& q) const {
			return quaternion(w + q.w, x + q.x, y + q.y, z + q.z);
		};
		quaternion operator-(const quaternion& q) const {
			return quaternion(w - q.w, x - q.x, y - q.y, z - q.z);
		};
		quaternion operator*(double f) const {
			return quaternion(w * f, x * f, y * f, z * f);
		};
		void operator+=(const quaternion& q) {
			w += q.w;
			x += q.x;
			y += q.y;
			z += q.z;
		};
		void operator-=(const quaternion& q) {
			w -= q.w;
			x -= q.x;
			y -= q.y;
			z -= q.z;
		};
		void operator*=(double f) {
			w *= f;
			x *= f;
			y *= f;
			z *= f;
		};
		quaternion operator*(const quaternion& q) const {
			return quaternion(
				w * q.w - x * q.x - y * q.y - z * q.z,
				w * q.x + x * q.w + y * q.z - z * q.y,
				w * q.y - x * q.z + y * q.w + z * q.x,
				w * q.z + x * q.y - y * q.x + z * q.w
			);
		};
	};

};
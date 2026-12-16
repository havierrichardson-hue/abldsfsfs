#pragma once
#include <cmath>
#include <algorithm>

struct QAngle {
	float pitch;
	float yaw;
	float roll;

	void Clamp() {
		pitch = std::clamp(pitch, -89.f, 89.f);
		yaw = std::clamp(yaw, -180.f, 180.f);
		roll = std::clamp(roll, -50.f, 50.f);
	}
};

struct Vector3 {
	float x, y, z;
	bool IsEmpty() const { return (x == 0.0f && y == 0.0f && z == 0.0f); }
	Vector3 operator+(const Vector3& other) const {
		return { x + other.x, y + other.y, z + other.z };
	}
	Vector3 operator*(float scalar) const {
		return { x * scalar, y * scalar, z * scalar };
	}
};
#pragma once


struct Quaternion {
	float w, x, y, z;

	Quaternion() : w(1), x(0), y(0), z(0) {}
	Quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

	// Conjugate of the quaternion
	Quaternion conjugate() const {
		return Quaternion(w, -x, -y, -z);
	}

	// Convert quaternion to rotation matrix
	void toMatrix(float* mat) const {
		mat[0] = 1 - 2 * (y * y + z * z);
		mat[1] = 2 * (x * y - w * z);
		mat[2] = 2 * (x * z + w * y);

		mat[3] = 2 * (x * y + w * z);
		mat[4] = 1 - 2 * (x * x + z * z);
		mat[5] = 2 * (y * z - w * x);

		mat[6] = 2 * (x * z - w * y);
		mat[7] = 2 * (y * z + w * x);
		mat[8] = 1 - 2 * (x * x + y * y);
	}
};

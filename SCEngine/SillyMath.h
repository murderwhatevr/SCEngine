#pragma once

#include <cmath>
#include <iostream>

const float PI = 2 * acos(0.0f);

namespace scm
{
	template <typename Derived, size_t N>
	class VectorBase
	{
	protected:
		float data[N];

	public:
		VectorBase()
		{
			for (size_t i = 0; i < N; i++) data[i] = 0;
		}

		float& operator[](size_t index)
		{
			return data[index];
		}

		const float& operator[](size_t index) const
		{
			return data[index];
		}

		Derived operator+(const Derived& other) const
		{
			Derived result;
			for (size_t i = 0; i < N; i++)
				result[i] = data[i] + other[i];
			return result;
		}

		Derived operator-(const Derived& other) const
		{
			Derived result;
			for (size_t i = 0; i < N; i++)
				result[i] = data[i] - other[i];
			return result;
		}

		Derived operator*(float scalar) const
		{
			Derived result;
			for (size_t i = 0; i < N; i++)
				result[i] = data[i] * scalar;
			return result;
		}

		Derived operator*(double scalar) const
		{
			Derived result;
			float s = static_cast<float>(scalar);
			for (size_t i = 0; i < N; i++)
				result[i] = data[i] * s;
			return result;
		}

		Derived operator*(int scalar) const
		{
			Derived result;
			for (size_t i = 0; i < N; i++)
				result[i] = data[i] * scalar;
			return result;
		}

		Derived& operator+=(const Derived& other)
		{
			for (size_t i = 0; i < N; i++)
				data[i] += other[i];
			return static_cast<Derived&>(*this);
		}

		Derived& operator-=(const Derived& other)
		{
			for (size_t i = 0; i < N; i++)
				data[i] -= other[i];
			return static_cast<Derived&>(*this);
		}

		Derived& operator=(const Derived& other)
		{
			if (this != &other)
			{
				for (size_t i = 0; i < N; i++)
					data[i] = other[i];
			}
			return static_cast<Derived&>(*this);
		}
	};

	class Vec2 : public VectorBase<Vec2, 2>
	{
	public:
		Vec2() : VectorBase() {}
		Vec2(float x, float y) : VectorBase()
		{
			data[0] = x; data[1] = y;
		}

		float& x() { return data[0]; }
		float& y() { return data[1]; }

		const float& x() const { return data[0]; }
		const float& y() const { return data[1]; }
	};

	class Vec3 : public VectorBase<Vec3, 3>
	{
	public:
		Vec3() : VectorBase() {}
		Vec3(float x, float y, float z) : VectorBase()
		{
			data[0] = x; data[1] = y; data[2] = z;
		}

		float& x() { return data[0]; }
		float& y() { return data[1]; }
		float& z() { return data[2]; }

		const float& x() const { return data[0]; }
		const float& y() const { return data[1]; }
		const float& z() const { return data[2]; }
	};

	class Vec4 : public VectorBase<Vec4, 4>
	{
	public:
		Vec4() : VectorBase() {}
		Vec4(float x, float y, float z, float w) : VectorBase()
		{
			data[0] = x; data[1] = y; data[2] = z; data[3] = w;
		}

		float& x() { return data[0]; }
		float& y() { return data[1]; }
		float& z() { return data[2]; }
		float& w() { return data[3]; }

		const float& x() const { return data[0]; }
		const float& y() const { return data[1]; }
		const float& z() const { return data[2]; }
		const float& w() const { return data[3]; }
	};

	class Mat4
	{
	public:
		float elements[16]; // Column major

		Mat4()
		{
			for (int i = 0; i < 16; i++)
				elements[i] = 0;
		}
		 
		Mat4(float value) // Identity matrix, PLEASE USE ONLY 1.0f!!!!!!
		{
			for (int i = 0; i < 16; i++)
				elements[i] = (i % 5 == 0) ? value : 0.0f;
		}

		Mat4 operator*(const Mat4& other) const
		{
			Mat4 result;
			for (int row = 0; row < 4; row++)
			{
				for (int col = 0; col < 4; col++)
				{
					for (int k = 0; k < 4; k++)
					{
						result.elements[col * 4 + row]
							+= elements[k * 4 + row] * other.elements[col * 4 + k];
					}
				}
			}
			return result;
		}
	};

	// Vector functions
	// -- Vector3 functions
	Vec3 Cross(Vec3 a, Vec3 b)
	{
		return Vec3(
			a.y() * b.z() - a.z() * b.y(),
			a.z() * b.x() - a.x() * b.z(),
			a.x() * b.y() - a.y() * b.x()
		);
	}

	Vec3 Normalize(Vec3 v)
	{
		float length = sqrtf(v.x() * v.x() + v.y() * v.y() + v.z() * v.z());
		return Vec3(
			v.x() / length,
			v.y() / length,
			v.z() / length
		);
	}

	Vec3 Negate(Vec3 v)
	{
		return Vec3(
			-v.x(),
			-v.y(),
			-v.z()
		);
	}

	float Dot(Vec3 a, Vec3 b)
	{
		return a.x() * b.x() + a.y() * b.y() + a.z() * b.z();
	}

	// Matrix functions
	// -- Mat4 functions
	Mat4 Translate(float x, float y, float z)
	{
		Mat4 m(1.0f);
		m.elements[12] = x;
		m.elements[13] = y;
		m.elements[14] = z;
		return m;
	}

	Mat4 Scale(float x, float y, float z)
	{
		Mat4 m(1.0f);
		m.elements[0] = x;
		m.elements[5] = y;
		m.elements[10] = z;
		return m;
	}

	Mat4 RotateX(float angle)
	{
		float c = cosf(angle);
		float s = sinf(angle);

		Mat4 m(1.0f);
		m.elements[5] = c;
		m.elements[6] = s;
		m.elements[9] = -s;
		m.elements[10] = c;
		return m;
	}

	Mat4 RotateY(float angle)
	{
		float c = cosf(angle);
		float s = sinf(angle);

		Mat4 m(1.0f);
		m.elements[0] = c;
		m.elements[2] = -s;
		m.elements[8] = s;
		m.elements[10] = c;
		return m;
	}

	Mat4 RotateZ(float angle)
	{
		float c = cosf(-angle);
		float s = sinf(-angle);

		Mat4 m(1.0f);
		m.elements[0] = c;
		m.elements[1] = s;
		m.elements[4] = -s;
		m.elements[5] = c;
		return m;
	}

	Mat4 LookAt(Vec3 eye, Vec3 center, Vec3 up)
	{
		Vec3 f = Normalize(center - eye);
		Vec3 r = Normalize(Cross(f, up));
		Vec3 u = Cross(r, f);

		Mat4 view(1.0f);

		view.elements[0] = r.x();
		view.elements[4] = r.y();
		view.elements[8] = r.z();

		view.elements[1] = u.x();
		view.elements[5] = u.y();
		view.elements[9] = u.z();

		view.elements[2] = -f.x();
		view.elements[6] = -f.y();
		view.elements[10] = -f.z();

		view.elements[12] = -Dot(r, eye);
		view.elements[13] = -Dot(u, eye);
		view.elements[14] = Dot(f, eye);

		return view;
	}

	Mat4 Perspective(float FOV, float aspect, float near, float far)
	{
		float f = 1.0f / tanf(FOV * 0.5f * (PI / 180.0f));
		Mat4 proj;

		proj.elements[0] = f / aspect;	// Scale X
		proj.elements[5] = f;			// Scale Y
		proj.elements[10] = (far + near) / (near - far); // Depth
		proj.elements[11] = -1.0f;
		proj.elements[14] = (2.0f * far * near) / (near - far);

		return proj;
	}
}
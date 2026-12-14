#ifndef VECT2_HPP
#define VECT2_HPP
#include <iostream>

struct vect2 {

	int x, y;

	vect2(int a = 0, int b = 0) : x(a), y(b) {}

	int operator[](int i) const { return (i == 0) ? x : y; }
	int &operator[](int i) { return (i == 0) ? x : y; }

	vect2 operator+(int i) const { return vect2(x + i, y + i); }
	vect2 operator-(int i) const { return vect2(x - i, y - i); }
	vect2 operator*(int i) const { return vect2(x * i, y * i); }

	vect2 operator+(const vect2 &v) const { return vect2(x + v.x, y + v.y); }
	vect2 operator-(const vect2 &v) const { return vect2(x - v.x, y - v.y); }
	vect2 operator*(const vect2 &v) const { return vect2(x * v.x, y * v.y); }

	vect2 &operator+=(int i) { x += i; y += i; return *this; }
	vect2 &operator-=(int i) { x -= i; y -= i; return *this; }
	vect2 &operator*=(int i) { x *= i; y *= i; return *this; }

	vect2 &operator+=(const vect2 &v) { x += v.x; y += v.y; return *this; }
	vect2 &operator-=(const vect2 &v) { x -= v.x; y -= v.y; return *this; }
	vect2 &operator*=(const vect2 &v) { x *= v.x; y *= v.y; return *this; }

	vect2 operator-() const { return vect2(-x, -y); }
	vect2 operator+() const { return *this; }

	// Prefijo: modifica y devuelve el objeto actualizado.
	vect2 &operator++() { x++; y++; return *this; }
	vect2 &operator--() { x--; y--; return *this; }

	// Postfijo: modifica y devuelve una copia del valor anterior.
	vect2 operator++(int) { vect2 tmp(*this); x++; y++; return tmp; }
	vect2 operator--(int) { vect2 tmp(*this); x--; y--; return tmp; }

	bool operator==(const vect2 &v) const { return (x == v.x && y == v.y); }
	bool operator!=(const vect2 &v) const { return !(*this == v); }
};

inline vect2 operator+(int i, const vect2 &v) { return v + i; }
inline vect2 operator*(int i, const vect2 &v) { return v * i; }
inline std::ostream &operator<<(std::ostream &os, const vect2 &v) {
	os << "{" << v[0] << ", " << v[1] << "}";
	return os;
}
#endif

#ifndef BIGINT_HPP
#define BIGINT_HPP
#include <iostream>
#include <string>
#include <cstddef>

class bigint {
	// Digitos en base 10, el mas significativo primero. Sin ceros a la izquierda ("0" para el cero). Ej.: bigint(1337) -> s = "1337" | bigint(0) -> s = "0" (nunca "" ni "000")
	std::string s;

public:
	bigint(unsigned long n = 0) {
		if (n == 0)
			s = "0";
		while (n > 0) {
			s.insert(s.begin(), static_cast<char>('0' + n % 10));
			n /= 10;
		}
	}

	// Ejemplo: "999" + "1"  ->  9+1=10 (escribe 0, acarreo 1) | 9+1=10 (0, acarreo 1) | 9+1=10 (0, acarreo 1) | acarreo 1  ->  "1000"
	bigint operator+(const bigint &b) const {
		bigint r;
		r.s.clear();
		int carry = 0;
		std::size_t i = s.size(), j = b.s.size();
		while (i > 0 || j > 0 || carry) {
			int sum = carry;
			if (i > 0) sum += s[--i] - '0';
			if (j > 0) sum += b.s[--j] - '0';
			r.s.insert(r.s.begin(), static_cast<char>('0' + sum % 10));
			carry = sum / 10;
		}
		return r;
	}
	bigint &operator+=(const bigint &b) { *this = *this + b; return *this; }

	// Prefijo: suma 1 y devuelve el valor nuevo.      b = 21;  ++b -> devuelve 22, b = 22
	bigint &operator++() { *this += 1; return *this; }
	// Postfijo: suma 1 y devuelve una copia del viejo. b = 22;  b++ -> devuelve 22, b = 23
	bigint operator++(int) { bigint tmp(*this); *this += 1; return tmp; }

	// Digitshift: multiplica / divide por 10^n.
	// << y >> agregan o quitan un 0, devuelven una copia y dejan el original intacto
	bigint operator<<(const bigint &n) const { bigint r(*this); r <<= n; return r; }
	bigint operator>>(const bigint &n) const { bigint r(*this); r >>= n; return r; }
	// <<= y >>= modifican el propio objeto b = 42; b <<= 3  -> b = 42000 | b = 0;  b <<= 5 -> b = 0 || b = 1337; b >>= 2  -> b = 13 | b = 42; b >>= 5 -> b = 0
	bigint &operator<<=(const bigint &n) {
		if (s != "0")
			s.append(n.toSize(), '0');
		return *this;
	}
	bigint &operator>>=(const bigint &n) {
		std::size_t k = n.toSize();
		if (k >= s.size())
			s = "0";
		else
			s.erase(s.size() - k);
		return *this;
	}

	// Sin ceros a la izquierda: a mayor longitud, mayor numero.
	bool operator==(const bigint &b) const { return s == b.s; }
	bool operator!=(const bigint &b) const { return s != b.s; }
	bool operator<(const bigint &b) const {
		if (s.size() != b.s.size())
			return s.size() < b.s.size();
		return s < b.s;
	}
	bool operator>(const bigint &b) const { return b < *this; }
	bool operator<=(const bigint &b) const { return !(b < *this); }
	bool operator>=(const bigint &b) const { return !(*this < b); }

	const std::string &str() const { return s; }

private:
	// Convierte el bigint a size_t para usarlo como cantidad de digitos a desplazar. Ej: bigint(12) -> "12" -> 0*10+1 = 1 -> 1*10+2 = 12
	std::size_t toSize() const {
		std::size_t r = 0;
		for (std::size_t i = 0; i < s.size(); i++)
			r = r * 10 + (s[i] - '0');
		return r;
	}
};

inline std::ostream &operator<<(std::ostream &os, const bigint &b) {
	return os << b.str();
}
#endif

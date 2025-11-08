#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cstdint>
using namespace std;

//1 
class Monomial {
public:
    double k;
    int pow;
    Monomial(double k, int pow) : k(k), pow(pow) {}
};

class Poly {
    vector<double> coeffs;
    void normalize() {
        while (!coeffs.empty() && coeffs.back() == 0) coeffs.pop_back();
    }
public:
    Poly(const vector<double>& c) : coeffs(c) { normalize(); }
    Poly operator+(const Poly& other) const {
        vector<double> res(max(coeffs.size(), other.coeffs.size()), 0);
        for (size_t i = 0; i < res.size(); ++i) {
            if (i < coeffs.size()) res[i] += coeffs[i];
            if (i < other.coeffs.size()) res[i] += other.coeffs[i];
        }
        return Poly(res);
    }
    Poly operator-(const Poly& other) const {
        vector<double> res(max(coeffs.size(), other.coeffs.size()), 0);
        for (size_t i = 0; i < res.size(); ++i) {
            if (i < coeffs.size()) res[i] += coeffs[i];
            if (i < other.coeffs.size()) res[i] -= other.coeffs[i];
        }
        return Poly(res);
    }
    Poly operator*(double scalar) const {
        vector<double> res = coeffs;
        for (double& c : res) c *= scalar;
        return Poly(res);
    }
    Poly operator*(const Monomial& m) const {
        vector<double> res(coeffs.size() + m.pow, 0);
        for (size_t i = 0; i < coeffs.size(); ++i)
            res[i + m.pow] = coeffs[i] * m.k;
        return Poly(res);
    }
    double operator[](size_t deg) const {
        return deg < coeffs.size() ? coeffs[deg] : 0;
    }
    bool operator==(const Poly& other) const {
        vector<double> a = coeffs, b = other.coeffs;
        while (!a.empty() && a.back() == 0) a.pop_back();
        while (!b.empty() && b.back() == 0) b.pop_back();
        return a == b;
    }
    bool isZero() const { return coeffs.empty(); }
};

//2 
class Duration {
public:
    int64_t seconds;
    Duration(int64_t s) : seconds(s) {}
    Duration operator+(const Duration& other) const { return Duration(seconds + other.seconds); }
    Duration operator-(const Duration& other) const { return Duration(seconds - other.seconds); }
    bool operator<(const Duration& other) const { return seconds < other.seconds; }
    bool operator==(const Duration& other) const { return seconds == other.seconds; }
    Duration operator*(int factor) const { return Duration(seconds * factor); }
    friend ostream& operator<<(ostream& os, const Duration& d) {
        os << d.seconds << "s"; return os;
    }
};

class Timestamp {
public:
    int64_t unix_time;
    Timestamp(int64_t t) : unix_time(t) {}
    Timestamp operator+(const Duration& d) const { return Timestamp(unix_time + d.seconds); }
    friend ostream& operator<<(ostream& os, const Timestamp& ts) {
        os << "Unix(" << ts.unix_time << ")"; return os;
    }
};

//3 
class Fahrenheit;
class Celsius {
    double value;
public:
    Celsius(double v) : value(v) {}
    bool operator<(const Celsius& other) const { return value < other.value; }
    bool operator==(const Celsius& other) const { return value == other.value; }
    Celsius operator+(double delta) const { return Celsius(value + delta); }
    Celsius& operator++() { value += 1; return *this; }
    Celsius& operator--() { value -= 1; return *this; }
    explicit operator double() const { return value; }
    bool operator==(const Fahrenheit& f) const;
};

class Fahrenheit {
    double value;
public:
    Fahrenheit(double v) : value(v) {}
    double toCelsius() const { return (value - 32) * 5.0 / 9.0; }
    friend class Celsius;
};

bool Celsius::operator==(const Fahrenheit& f) const {
    return abs(value - f.toCelsius()) < 1e-9;
}

//4 
class Alpha {
public:
    double a;
    Alpha(double a) : a(a) {}
};

class Color {
    int r, g, b;
public:
    Color(int r, int g, int b) : r(r), g(g), b(b) {}
    Color operator+(const Color& other) const {
        return Color(min(r + other.r, 255), min(g + other.g, 255), min(b + other.b, 255));
    }
    Color operator*(double brightness) const {
        return Color(min(int(r * brightness), 255), min(int(g * brightness), 255), min(int(b * brightness), 255));
    }
    Color operator*(const Alpha& a) const {
        return Color(int(r * a.a), int(g * a.a), int(b * a.a));
    }
    bool operator==(const Color& other) const {
        return r == other.r && g == other.g && b == other.b;
    }
    friend ostream& operator<<(ostream& os, const Color& c) {
        os << "#" << hex << setw(2) << setfill('0') << c.r
            << setw(2) << c.g << setw(2) << c.b << dec;
        return os;
    }
};

//5  
class KiB {
public:
    int64_t kib;
    KiB(int64_t k) : kib(k) {}
};

class FileSize {
    int64_t bytes;
public:
    FileSize(int64_t b) : bytes(b) {}
    FileSize operator+(const FileSize& other) const { return FileSize(bytes + other.bytes); }
    FileSize operator-(const FileSize& other) const { return FileSize(bytes - other.bytes); }
    bool operator>(const FileSize& other) const { return bytes > other.bytes; }
    bool operator==(const FileSize& other) const { return bytes == other.bytes; }
    FileSize operator+(const KiB& k) const { return FileSize(bytes + k.kib * 1024); }
    FileSize operator*(double ratio) const { return FileSize(int64_t(bytes * ratio)); }
    FileSize operator>>(int shift) const { return FileSize(bytes >> shift); }
};

//6 
class Degrees;
class Angle {
    double rad;
    static double normalize(double r) {
        while (r >= M_PI) r -= 2 * M_PI;
        while (r < -M_PI) r += 2 * M_PI;
        return r;
    }
public:
    Angle(double r) : rad(normalize(r)) {}
    Angle operator+(const Angle& other) const { return Angle(rad + other.rad); }
    Angle operator-(const Angle& other) const { return Angle(rad - other.rad); }
    Angle operator*(int times) const { return Angle(rad * times); }
    bool operator==(const Degrees& d) const;
    Angle operator+() const { return Angle(rad); }
    Angle operator-() const { return Angle(-rad); }
    friend ostream& operator<<(ostream& os, const Angle& a) {
        os << a.rad * 180 / M_PI << "°"; return os;
    }
};

class Degrees {
    double deg;
public:
    Degrees(double d) : deg(d) {}
    double toRad() const { return deg * M_PI / 180.0; }
    friend class Angle;
};

bool Angle::operator==(const Degrees& d) const {
    return abs(rad - d.toRad()) < 1e-9;
}

//7
class Odds;
class Probability {
    double p;
public:
    Probability(double p) : p(p) {}
    Probability operator*(const Probability& other) const { return Probability(p * other.p); }
    Probability operator+(const Probability& other) const { return Probability(p + other.p); }
    bool operator==(const Odds& o) const;
    Probability& operator+=(double delta) {
        p = min(max(p + delta, 0.0), 1.0); return *this;
    }
    friend ostream& operator<<(ostream& os, const Probability& pr) {
        os << fixed << setprecision(2) << pr.p * 100 << "%"; return os;
    }
};

class Odds {
    int a, b;
public:
    Odds(int a, int b) : a(a), b(b) {}
    double toProb() const { return double(a) / (a + b); }
    friend class Probability;
};

bool Probability::operator==(const Odds& o) const {
    return abs(p - o.toProb()) < 1e-9;
}

//8 
class Rational {
    int num, den;
    void
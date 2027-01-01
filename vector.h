#ifndef VECTOR_H
#define VECTOR_H

#include <cmath>
#include <iostream>

constexpr double PI = 3.14159265358979323846;

class Vector {
public:
    double mag;
    double angle;  

    Vector(double mag, double angle) : mag(mag), angle(angle) {}

    double length() const {
        return mag; 
    }
    double get_angle() const { 
        return angle; 
    }
    Vector operator-() const {
        return Vector(mag, angle + 180); 
    }
};

inline std::ostream& operator<<(std::ostream &out, const Vector &v){
    return out << v.mag << " " << v.angle;
}

inline double bw_angle(const Vector &v, const Vector &u){
    double a = u.angle - v.angle;
    return a < 0 ? a + 360 : a;
}

inline double angle_of_R_vector(const Vector &v, const Vector &u){
    double a = bw_angle(v, u) * (PI/180);
    double phi = std::atan2(u.mag * std::sin(a), v.mag + u.mag * std::cos(a));
    return phi * (180/PI) + v.angle;
}

inline Vector operator+(const Vector &v, const Vector &u){
    double a = bw_angle(v, u) * (PI/180);
    double R = v.mag*v.mag + u.mag*u.mag + 2*u.mag*v.mag*std::cos(a);
    return Vector(std::sqrt(R), angle_of_R_vector(v, u));
}

inline Vector operator-(const Vector &v, const Vector &u){
    return v + (-u);
}

inline double dot(const Vector &v, const Vector &u){
    return v.mag * u.mag * std::cos(bw_angle(v, u) * (PI/180));
}

inline double cross(const Vector &v, const Vector &u){
    return v.mag * u.mag * std::sin(bw_angle(v, u) * (PI/180));
}

#endif
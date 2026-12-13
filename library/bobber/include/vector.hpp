#pragma once

#include <cmath>

namespace BOB {

template <typename T>
class Vector3 {
public:
    Vector3(T x = 0,  T y = 0, T z = 0) 
    : x_(x), y_(y), z_(z) 
    {
         //...
    } 

    Vector3<T>& operator+=(const Vector3<T>& rhs) {
        this->x_ += rhs.x_;
        this->y_ += rhs.y_;
        this->z_ += rhs.z_;
        return *this;
    }

    Vector3<T>& operator+=(T rhs) {
        this->x_ +=  rhs;
        this->y_ +=  rhs;
        this->z_ +=  rhs;
        return *this;
    }

    Vector3<T> operator+(const Vector3<T>& rhs) const {
        return Vector3<T>(x_ + rhs.x_, y_ + rhs.y_, z_ + rhs.z_);
    }

    Vector3<T> operator-(const Vector3<T>& rhs) const {
        return Vector3<T>(x_ - rhs.x_, y_ - rhs.y_, z_ - rhs.z_);
    }    

    Vector3<T> operator+( const T &scalar) const {
        return Vector3<T>(x_ + scalar, y_ + scalar, z_ + scalar);
    }
    friend Vector3<T> operator+(const T& s, const Vector3<T>& v) { return v + s; }

    Vector3<T> operator*( const T &scalar ) const {
        return Vector3<T>(x_ * scalar, y_ * scalar, z_ * scalar);
    }
    friend Vector3<T> operator*(const T& s, const Vector3<T>& v) { return v * s; }

    Vector3<T> operator/(const T &scalar) const {
        return Vector3<T>(x_ / scalar, y_ / scalar, z_ / scalar);
    }

    T length() const {
        return std::sqrt(lengthSquared());
    }

    T lengthSquared() const {
        return x_ * x_ + y_ * y_ + z_ * z_;
    }

    T getX() const { return x_; }
    T getY() const { return y_; }
    T getZ() const { return z_; }   

    void setX(T x) { x_ = x; }
    void setY(T y) { y_ = y; }
    void setZ(T z) { z_ = z; }


    void normalise() {
        // convert to a unit vector?
        T len = length();
        x_ /= len;
        y_ /= len;
        z_ /= len;
    }

    private:
        T x_, y_, z_;   
};


} // namespace BOB
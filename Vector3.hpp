#ifndef VECTOR3_4620
#define VECTOR3_4620

#include<iostream>

struct Vector3
{
  float x, y, z;

  //this is padding for power of 2 alignment, 4/8/16 floats for vector registers.
  //float w;

  Vector3 &operator+=(const Vector3 &rhs);
 
  Vector3 &operator-=(const Vector3 &rhs);

  Vector3 &operator*=(const float rhs);

  Vector3 &operator/=(const float rhs);

  float dot(const Vector3 &rhs);

  Vector3 cross(const Vector3 &rhs);

  float length();

  Vector3 normalize();
};

Vector3 operator+(Vector3 lhs, const Vector3 &rhs);

Vector3 operator-(Vector3 lhs, const Vector3 &rhs);

Vector3 operator*(Vector3 lhs, const float rhs);

bool operator==(Vector3 lhs, Vector3 rhs);

std::ostream &operator<<(std::ostream &os, const Vector3 &v);

#endif
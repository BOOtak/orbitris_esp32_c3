#pragma once

struct Vector2 {
  float x;
  float y;
};

struct Rectangle {
  float x;       // Rectangle top-left corner position x
  float y;       // Rectangle top-left corner position y
  float width;   // Rectangle width
  float height;  // Rectangle height
};

constexpr Vector2 operator+(const Vector2& v1, const Vector2& v2) {
  return { v1.x + v2.x, v1.y + v2.y };
}

constexpr Vector2 operator*(const Vector2& v, float scale) {
  return { v.x * scale, v.y * scale };
}

constexpr void operator*=(Vector2& v, float scale) {
  v.x *= scale;
  v.y *= scale;
}

constexpr Vector2 operator-(const Vector2& v1, const Vector2& v2) {
  return { v1.x - v2.x, v1.y - v2.y };
}

constexpr void operator+=(Vector2& v1, const Vector2& v2) {
  v1.x += v2.x;
  v1.y += v2.y;
}

#include <cmath>
#include <lib/calc/Math.h>
#include <lib/exceptions.h>

float Math::mod(float a, float b) {
    return fmodf(a, b);
}

float Math::sqrt(float x) {
    return sqrtf(x);
}

float Math::sin(float angle) {
    return sinf(angle);
}

float Math::sinNormalized(float angle) {
    return (Math::sin(angle) + 1.0f) / 2.0f;
}

float Math::cos(float angle) {
    return cosf(angle);
}

float Math::tan(float angle) {
    return tanf(angle);
}

float Math::arcsin(float x) {
    if (x > 1.0f || x < -1.0f) throw ArgumentException(L"x must be between [-1;+1].");
    return asinf(x);
}

float Math::arccos(float x) {
    if (x > 1.0f || x < -1.0f) throw ArgumentException(L"x must be between [-1;+1].");
    return acosf(x);
}

float Math::arctan(float x) {
    return atanf(x);
}

float Math::arctan2(float y, float x) {
    return atan2f(y, x);
}

float Math::power(float x, float pow) {
    return powf(x, pow);
}

float Math::logE(float x) {
    return logf(x);
}

float Math::round(float x, float precision) {
    return std::round(x / precision) * precision;
}

float Math::normalizeRadians(float radians) {
    while (radians > Math::piDouble) radians -= Math::piDouble;
    while (radians < -Math::piDouble) radians += Math::piDouble;

    return radians;
}

float Math::lerp(float start, float end, float factor) {
    return start + factor * (end - start);
}

Vector3 Math::lerp(Vector3 start, Vector3 end, float factor) {
    Vector3 result;
    result.x = lerp(start.x, end.x, factor);
    result.y = lerp(start.y, end.y, factor);
    result.z = lerp(start.z, end.z, factor);

    return result;
}

float Math::smoothstep(float start, float end, float x) {
    if (x <= start) return 0.0f;
    if (x >= end) return 1.0f;
    float t = Numeric::clamp((x - start) / (end - start), 0.0f, 1.0f);
    float result = t * t * (3.0f - 2.0f * t);

    return result;
}

float Math::smoothstep2(float start, float end, float factor) {
    return start + (end - start) * (factor * factor * (3.0f - 2.0f * factor));
}

Vector3 Math::smoothstep2(Vector3 start, Vector3 end, float factor) {
    Vector3 result;
    result.x = smoothstep2(start.x, end.x, factor);
    result.y = smoothstep2(start.y, end.y, factor);
    result.z = smoothstep2(start.z, end.z, factor);

    return result;
}

Vector3 Math::rotatePoint(Vector3 point, float angle, Vector3 pivotAxis, Vector3 pivotPoint) {
    point.sub(pivotPoint);

    // Формула Родрига
    // cos * point + (pivotAxis, point) * (1 - cos) * pivotAxis + sin * [pivotAxis, point]
    // a + b + c

    float sin = Math::sin(angle);
    float cos = Math::cos(angle);

    Vector3 a(point);
    a.mul(cos);

    Vector3 b(pivotAxis);
    b.mul(pivotAxis.dotProduct(point));
    b.mul(1.0f - cos);

    Vector3 c(pivotAxis);
    c.crossProduct(point);
    c.mul(sin);

    a.add(b);
    a.add(c);

    // Формула Родрига

    a.add(pivotPoint);

    return a;
}

// ищит аргумент, при котором ф-я достигает максимума на отрезке [left; right]
// чтобы поиск работал корректно, у ф-ции должен быть только один максимум на отрезке
float Math::getArgumentForMaxValue(IUnaryFunction& function, float left, float right, float eps) {
    // тернарный поиск
    while ((right - left) > eps) {
        float m1 = left + (right - left) / 3.0f;
        float m2 = right - (right - left) / 3.0f;
        if (function.getValue(m1) < function.getValue(m2)) {
            left = m1;
        } else {
            right = m2;
        }
    }

    return (right + left) / 2.0f;
}

bool Math::formOuterCorner(Vector3 a, Vector3 b, Vector3 n) {
    // подробности тут 'docs\outer corner.png'
    Vector3 ab = a;
    ab.crossProduct(b);
    if (ab.isZero()) return false;
    Vector3 m = a;
    m.crossProduct(n);

    // векторные произведения [a,b] и [a,n] разнонаправлены => внешний угол

    return !ab.isCollinear(m, 0.1f);
}

#include <lib/HashCode.h>
#include <lib/calc/Math.h>
#include <lib/calc/Vector3.h>

Vector3::Vector3() : Vector3(0.0f, 0.0f, 0.0f) {
}

Vector3::Vector3(float valueX, float valueY, float valueZ) {
    set(valueX, valueY, valueZ);
}

Vector3::Vector3(float xyz) {
    set(xyz, xyz, xyz);
}

void Vector3::set(float valueX, float valueY, float valueZ) {
    x = valueX;
    y = valueY;
    z = valueZ;
}

void Vector3::set(const Vector3 v) {
    set(v.x, v.y, v.z);
}

void Vector3::setZero() {
    set(0.0f, 0.0f, 0.0f);
}

bool Vector3::isZero(float eps) {
    return
        Numeric::floatEquals(x, 0.0f, eps) &&
        Numeric::floatEquals(y, 0.0f, eps) &&
        Numeric::floatEquals(z, 0.0f, eps);
}

bool Vector3::equals(Object& v) {
    Vector3& other = (Vector3&)v;
    return x == other.x && y == other.y && z == other.z;
}

bool Vector3::equals(Object& v, float eps) {
    Vector3& other = (Vector3&)v;
    return
        Numeric::floatEquals(x, other.x, eps) &&
        Numeric::floatEquals(y, other.y, eps) &&
        Numeric::floatEquals(z, other.z, eps);
}

int Vector3::getHashCode() {
    HashCode hash;
    hash.add(x);
    hash.add(y);
    hash.add(z);
    int code = hash.getResult();

    return code;
}

bool Vector3::lengthEquals(float value, float eps) {
    return Numeric::floatEquals(getLength(), value, eps);
}

float Vector3::getLength() {
    return Math::sqrt(x * x + y * y + z * z);
}

float Vector3::getLengthSquared() {
    return x * x + y * y + z * z;
}

float Vector3::getLengthTo(Vector3 v) {
    float dx = x - v.x;
    float dy = y - v.y;
    float dz = z - v.z;

    return Math::sqrt(dx * dx + dy * dy + dz * dz);
}

float Vector3::getLengthSquaredTo(Vector3 v) {
    float dx = x - v.x;
    float dy = y - v.y;
    float dz = z - v.z;

    return dx * dx + dy * dy + dz * dz;
}

Vector3 Vector3::getDirectionTo(Vector3 v) {
    v.sub(*this);
    return v;
}

Vector3 Vector3::getMiddleTo(Vector3 v) {
    Vector3 middle = getDirectionTo(v);
    middle.div(2.0f);
    middle.add(*this);

    return middle;
}

void Vector3::setLength(float newLength) {
    if (newLength < 0.0f) throw InvalidVectorLengthException();
    float currentLength = getLength();
    // не разрешаем менять длину вектора на ноль, даже если текущий вектор уже нулевой
    raiseErrorIfCurrentLengthZero(currentLength);
    mul(newLength / currentLength);
}

void Vector3::add(Vector3 v) {
    x += v.x;
    y += v.y;
    z += v.z;
}

void Vector3::addMultiplied(Vector3 v, float multipliedBy) {
    x += multipliedBy * v.x;
    y += multipliedBy * v.y;
    z += multipliedBy * v.z;
}

void Vector3::sub(Vector3 v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
}

void Vector3::subMultiplied(Vector3 v, float multipliedBy) {
    x -= multipliedBy * v.x;
    y -= multipliedBy * v.y;
    z -= multipliedBy * v.z;
}

void Vector3::mul(float a) {
    x *= a;
    y *= a;
    z *= a;
}

void Vector3::mul(Vector3 v) {
    x *= v.x;
    y *= v.y;
    z *= v.z;
}

void Vector3::div(float a) {
    x /= a;
    y /= a;
    z /= a;
}

void Vector3::div(Vector3 v) {
    x /= v.x;
    y /= v.y;
    z /= v.z;
}

float Vector3::dotProduct(Vector3 v) {
    return x * v.x + y * v.y + z * v.z;
}

void Vector3::crossProduct(Vector3 v) {
    float px = y * v.z - z * v.y;
    float py = z * v.x - x * v.z;
    float pz = x * v.y - y * v.x;
    x = px;
    y = py;
    z = pz;
}

void Vector3::normalize() {
    float currentLength = getLength();
    raiseErrorIfCurrentLengthZero(currentLength);
    x /= currentLength;
    y /= currentLength;
    z /= currentLength;
}

Vector3 Vector3::getNormalized() {
    Vector3 normalized = *this;
    normalized.normalize();

    return normalized;
}

bool Vector3::isCollinear(Vector3 v, float eps) {
    float dot = dotProduct(v) / (getLength() * v.getLength());

    return Numeric::floatEquals(dot, 1.0f, eps);
}

void Vector3::reflectBy(Vector3 normal) {
    // reflected = vector - 2 * (vector * normal) * normal
    float product = 2.0f * dotProduct(normal);
    x -= product * normal.x;
    y -= product * normal.y;
    z -= product * normal.z;
}

void Vector3::projectOn(Vector3 normal) {
    float currentLength = getLength();
    raiseErrorIfCurrentLengthZero(currentLength);
    float dot = dotProduct(normal);
    normalize();
    mul(dot);
}

void Vector3::round(float precision) {
    x = Math::round(x, precision);
    y = Math::round(y, precision);
    z = Math::round(z, precision);
}

Vector3& Vector3::getLongest(Collection<Vector3>& vectors) {
    Vector3* longest = &vectors[0];
    float longestLengthSquared = longest->getLengthSquared();
    for (int i = 1; i < vectors.getCount(); i++) {
        float lengthSquared = vectors[i].getLengthSquared();
        if (lengthSquared > longestLengthSquared) {
            longest = &vectors[i];
            longestLengthSquared = lengthSquared;
        }
    }

    return *longest;
}

Vector3 Vector3::getRightNormal(Vector3 front, Vector3 up) {
    Vector3 result = front;
    result.crossProduct(up);
    result.normalize();

    return result;
}

Vector3 Vector3::getUpNormal(Vector3 right, Vector3 front) {
    Vector3 result = right;
    result.crossProduct(front);
    result.normalize();

    return result;
}

Vector3 Vector3::getAxisOrZero(Vector3 from, Vector3 to) {
    Vector3 result = from;
    result.crossProduct(to);
    if (!result.isZero()) {
        result.normalize();
    }

    return result;
}

void Vector3::raiseErrorIfCurrentLengthZero(float length) {
    if (length == 0.0f) {
        throw InvalidVectorLengthException();
    }
}

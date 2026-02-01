#pragma once

#include <Jolt/Jolt.h>
#include <Jolt/Math/Vec3.h>
#include <Jolt/Math/Quat.h>
#include <raylib.h>
#include <raymath.h>

namespace hitmarker {

// Jolt → raylib conversions (both Y-up right-handed, just different types)
inline Vector3 toRaylib(const JPH::Vec3& v) {
    return { v.GetX(), v.GetY(), v.GetZ() };
}

inline Vector3 toRaylib(const JPH::RVec3& v) {
    return { static_cast<float>(v.GetX()), static_cast<float>(v.GetY()), static_cast<float>(v.GetZ()) };
}

inline ::Quaternion toRaylib(const JPH::Quat& q) {
    return { q.GetX(), q.GetY(), q.GetZ(), q.GetW() };
}

// raylib → Jolt conversions
inline JPH::Vec3 toJolt(const Vector3& v) {
    return JPH::Vec3(v.x, v.y, v.z);
}

inline JPH::RVec3 toJoltR(const Vector3& v) {
    return JPH::RVec3(static_cast<double>(v.x), static_cast<double>(v.y), static_cast<double>(v.z));
}

inline JPH::Quat toJolt(const ::Quaternion& q) {
    return JPH::Quat(q.x, q.y, q.z, q.w);
}

// Lerp helper for Vector3
inline Vector3 lerpV3(const Vector3& a, const Vector3& b, float t) {
    return {
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t
    };
}

} // namespace hitmarker

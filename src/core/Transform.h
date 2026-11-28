#pragma once

#include "core/Math.h"

// Scale, then rotate, then translate.
struct Transform {
    float3 position;
    quat rotation;
    float scale = 1.0f;

    float3 Apply(float3 p) const { return position + Rotate(rotation, p * scale); }
    // this applied after child
    Transform operator*(const Transform& child) const {
        return {Apply(child.position), Normalize(rotation * child.rotation), scale * child.scale};
    }
    // The transform that undoes this one.
    Transform Inverse() const {
        quat back = Conjugate(rotation);
        return {Rotate(back, -position) / scale, back, 1.0f / scale};
    }
};

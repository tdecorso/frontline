#include <math.h>
#include <stddef.h>
#include "gmath.h"

#define MAT4_AT(m, i, j) (m[(i) + (j) * 4])

struct vec3 vec3_add(struct vec3 a, struct vec3 b) {
    return (struct vec3) {a.x + b.x, a.y + b.y, a.z + b.z};
}

struct vec3 vec3_sub(struct vec3 a, struct vec3 b) {
    return (struct vec3) {a.x - b.x, a.y - b.y, a.z - b.z};
}

struct vec3 vec3_scale(struct vec3 a, float s) {
    return (struct vec3) {a.x * s, a.y * s, a.z * s};
}

float vec3_norm(struct vec3 a) {
    return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z);
}

float vec3_dot(struct vec3 a, struct vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * a.z;
}

struct vec3 vec3_cross(struct vec3 a, struct vec3 b) {
    return (struct vec3) {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

struct mat4 mat4_identity() {
    struct mat4 mat = {0};
    MAT4_AT(mat.m, 0, 0) = 1.0f;
    MAT4_AT(mat.m, 1, 1) = 1.0f;
    MAT4_AT(mat.m, 2, 2) = 1.0f;
    MAT4_AT(mat.m, 3, 3) = 1.0f;
    return mat;
}

struct mat4 mat4_add(struct mat4 a, struct mat4 b) {
    struct mat4 mat = {0};
    for (size_t i = 0; i < 4; i++) {
        for (size_t j = 0; j < 4; j++) {
            MAT4_AT(mat.m, i, j) = MAT4_AT(a.m, i, j) + MAT4_AT(b.m, i, j);
        }
    }
    return mat;
}

struct mat4 mat4_sub(struct mat4 a, struct mat4 b) {
    struct mat4 mat = {0};
    for (size_t i = 0; i < 4; i++) {
        for (size_t j = 0; j < 4; j++) {
            MAT4_AT(mat.m, i, j) = MAT4_AT(a.m, i, j) - MAT4_AT(b.m, i, j);
        }
    }
    return mat;
}

struct mat4 mat4_mult(struct mat4 a, struct mat4 b) {
    struct mat4 mat = {0};
    for (size_t i = 0; i < 4; i++) {
        for (size_t j = 0; j < 4; j++) {
            float total = 0.0f;
            for (size_t k = 0; k < 4; k++) {
                total += MAT4_AT(a.m, i, k) * MAT4_AT(b.m, k, j);
            }
            MAT4_AT(mat.m, i, j) = total;
        }
    }
    return mat;
}

struct vec3 vec3_normalize(struct vec3 a) {
    float l = vec3_norm(a);
    if (l <= 1e-6) return (struct vec3) {0};
    return vec3_scale(a, 1/l);
}

struct mat4 mat4_rotation(float radians, struct vec3 axis) {
    axis = vec3_normalize(axis);
    struct mat4 mat = {0};
    float c = cosf(radians);
    float s = sinf(radians);

    float ic = 1 - c;

    MAT4_AT(mat.m, 0, 0) = c + axis.x * axis.x * ic;
    MAT4_AT(mat.m, 0, 1) = axis.x * axis.y * ic - axis.z * s;
    MAT4_AT(mat.m, 0, 2) = axis.x * axis.z * ic + axis.y * s;
    MAT4_AT(mat.m, 1, 0) = axis.y * axis.x * ic + axis.z * s;
    MAT4_AT(mat.m, 1, 1) = c + axis.y * axis.y * ic;
    MAT4_AT(mat.m, 1, 2) = axis.y * axis.z * ic - axis.x * s;
    MAT4_AT(mat.m, 2, 0) = axis.z * axis.x * ic - axis.y * s;
    MAT4_AT(mat.m, 2, 1) = axis.z * axis.y * ic + axis.x * s;
    MAT4_AT(mat.m, 2, 2) = c + axis.z * axis.z * ic;
    MAT4_AT(mat.m, 3, 3) = 1.0f;

    return mat;
}

struct mat4 mat4_transformation(struct vec3 translation, struct vec3 scaling) {
    struct mat4 mat = {0};
    MAT4_AT(mat.m, 0, 0) = scaling.x;
    MAT4_AT(mat.m, 1, 1) = scaling.y;
    MAT4_AT(mat.m, 2, 2) = scaling.z;
    MAT4_AT(mat.m, 3, 3) = 1.0f;
    MAT4_AT(mat.m, 0, 3) = translation.x;
    MAT4_AT(mat.m, 1, 3) = translation.y;
    MAT4_AT(mat.m, 2, 3) = translation.z;
    return mat;
}

struct mat4 mat4_perspective_projection(float fov, float aspect, float near, float far) {
    struct mat4 mat = {0};
    float f = 1 / tanf(fov * 0.5f);
    MAT4_AT(mat.m, 0, 0) = f / aspect;
    MAT4_AT(mat.m, 1, 1) = f;
    MAT4_AT(mat.m, 2, 2) = (far + near) / (near - far);
    MAT4_AT(mat.m, 2, 3) = 2 * far * near / (near - far);
    MAT4_AT(mat.m, 3, 2) = -1.0f;
    return mat;
}

struct mat4 mat4_orthogonal_projection(float left, float right, float bottom, float top, float near, float far) {
    struct mat4 mat = {0};
    MAT4_AT(mat.m, 0, 0) = 2 / (right - left);
    MAT4_AT(mat.m, 1, 1) = 2 / (top - bottom);
    MAT4_AT(mat.m, 1, 3) = (top + bottom) / (bottom - top);
    MAT4_AT(mat.m, 0, 3) = (right + left) / (left - right);
    MAT4_AT(mat.m, 2, 2) = 2 / (near - far);
    MAT4_AT(mat.m, 2, 3) = (far + near) / (near - far);
    MAT4_AT(mat.m, 3, 3) = 1.0f;
    return mat;
}

static struct vec4 row_at(struct mat4 m, size_t i) {
    return (struct vec4) {
        MAT4_AT(m.m, i, 0),
        MAT4_AT(m.m, i, 1),
        MAT4_AT(m.m, i, 2),
        MAT4_AT(m.m, i, 3)};
}

static float vec4_dot(struct vec4 a, struct vec4 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

struct vec4 mat4_vec4(struct mat4 a, struct vec4 b) {
    struct vec4 v = {0};
    v.x = vec4_dot(row_at(a, 0), b);
    v.y = vec4_dot(row_at(a, 1), b);
    v.z = vec4_dot(row_at(a, 2), b);
    v.w = vec4_dot(row_at(a, 3), b);
    return v;
}

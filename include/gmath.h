#pragma once

struct vec3 {
    float x;
    float y;
    float z;
};

struct vec3 vec3_add(struct vec3 a, struct vec3 b);
struct vec3 vec3_sub(struct vec3 a, struct vec3 b);
struct vec3 vec3_scale(struct vec3 a, float s);
float vec3_norm(struct vec3 a);
float vec3_dot(struct vec3 a, struct vec3 b);
struct vec3 vec3_cross(struct vec3 a, struct vec3 b);
struct vec3 vec3_normalize(struct vec3 a);

struct vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct mat4 {
    float m[16];
};

struct mat4 mat4_identity();
struct mat4 mat4_add(struct mat4 a, struct mat4 b);
struct mat4 mat4_sub(struct mat4 a, struct mat4 b);
struct mat4 mat4_mult(struct mat4 a, struct mat4 b);
struct vec4 mat4_vec4(struct mat4 a, struct vec4 b);
struct mat4 mat4_rotation(float radians, struct vec3 axis);
struct mat4 mat4_transformation(struct vec3 translation, struct vec3 scaling);
struct mat4 mat4_perspective_projection(float fov_radians, float aspect, float near, float far);
struct mat4 mat4_orthogonal_projection(float left, float right, float bottom, float top, float near, float far);

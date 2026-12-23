#include "pipeline.h"

struct vec3 viewport(float left, float bottom, float w, float h, float near, float far, struct vec3 ndc) {
    struct vec3 sc = {0};
    sc.x = w * 0.5f * ndc.x + left + w * 0.5f;
    sc.y = bottom + (1.0f - ndc.y) * h * 0.5f;
    sc.z = (far - near) * 0.5f * ndc.z + (far + near) * 0.5f;
    return sc;
}

bool clip_to_ndc(struct vec4 clip, struct vec3 *ndc) {
    if (!ndc || clip.w <= 1e-6f) return true;
    ndc->x = clip.x / clip.w;
    ndc->y = clip.y / clip.w;
    ndc->z = clip.z / clip.w;
    return false;
}

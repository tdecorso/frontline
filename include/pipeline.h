#pragma once

#include "gmath.h"

bool clip_to_ndc(struct vec4 clip, struct vec3 *ndc);

struct vec3 viewport(float left, float bottom, float w, float h, float near, float far, struct vec3 ndc);

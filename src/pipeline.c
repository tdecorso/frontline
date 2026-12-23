#include "pipeline.h"

void viewport(float left, float bottom, float w, float h, float near, float far, float *x, float *y, float *z) {
    if (!x || !y || !z) return;
    *x = w * 0.5f * (*x) + left + w  * 0.5f;
    *y = (1.0f - *y) * h * 0.5f;
    *z = (far - near) * 0.5f * (*z) + (far + near) * 0.5f;
}

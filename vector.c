#include "vector.h"
#include <math.h>

vec2 rotate(vec2 v, float angle) {
    vec2 dest;
    dest.x = v.x * cosf(angle) - v.y * sinf(angle);
    dest.y = v.x * sinf(angle) + v.y * cosf(angle);
    return dest;
}

vec2 add(vec2 a, vec2 b) {
    vec2 v;
    v.x = a.x + b.x;
    v.y = a.y + b.y;
    return v;
}

vec2 scale(vec2 v, float s) {
    vec2 dest;
    dest.x = v.x * s;
    dest.y = v.y * s;
    return dest;
}

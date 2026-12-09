#ifndef VECTOR_H_
#define VECTOR_H_

typedef struct {
    float x;
    float y;
} vec2;

vec2 rotate(vec2 v, float angle);
vec2 scale(vec2 v, float s);
vec2 add(vec2 a, vec2 b);

#endif /* VECTOR_H_ */

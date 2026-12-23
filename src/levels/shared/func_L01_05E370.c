/* func_L01_05E370 -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enlarges a sphere, given as center and radius, so that it also encloses a
 * second sphere. When the centers differ it takes the outermost point of each
 * sphere along the line through both centers, moves the center to the middle
 * of these two points and sets the radius to half their distance. When the
 * centers coincide only the radius changes, to the larger of the two.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_065880.c.
 */

typedef struct Sphere {
    float center[3];
    float radius;
} Sphere;

extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void AddScaled3(float *out, const float *base, const float *dir, float scale)
{
    out[0] = base[0] + dir[0] * scale;
    out[1] = base[1] + dir[1] * scale;
    out[2] = base[2] + dir[2] * scale;
}

static __inline__ void Middle3(float *out, const float *a, const float *b)
{
    out[0] = (a[0] + b[0]) * 0.5f;
    out[1] = (a[1] + b[1]) * 0.5f;
    out[2] = (a[2] + b[2]) * 0.5f;
}

static __inline__ float Distance3(const float *a, const float *b)
{
    float dx = a[0] - b[0];
    float dy = a[1] - b[1];
    float dz = a[2] - b[2];

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ unsigned char Normalize3(float *out, const float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len < 9.5367431640625e-07f)
        return 0;
    len = sqrtf(len);
    inv = 1.0f / len;
    out[0] = inv * v[0];
    out[1] = inv * v[1];
    out[2] = inv * v[2];
    return 1;
}

void func_L01_05E370(Sphere *s, const float *center, float radius)
{
    float delta[4];
    float dir[4];
    float far[4];
    float near[4];

    Sub3(delta, s->center, center);
    if (Normalize3(dir, delta)) {
        AddScaled3(far, center, dir, -radius);
        AddScaled3(near, s->center, dir, s->radius);
        Middle3(s->center, far, near);
        s->radius = Distance3(near, s->center);
    } else {
        s->radius = (s->radius + radius + fabsf(radius - s->radius)) * 0.5f;
    }
}

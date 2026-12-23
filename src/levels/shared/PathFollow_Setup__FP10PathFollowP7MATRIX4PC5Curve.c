/* PathFollow_Setup__FP10PathFollowP7MATRIX4PC5Curve -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two words of a record, puts a frame at the first point of a path and
 * turns it level towards the second point. It then sets a byte of the record
 * to 1 and calls a routine with the frame position and a distance of 0.2.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1CF728.c.
 */

typedef struct {
    int w0;
    int w4;
    unsigned char b8;
} Head;

typedef struct {
    char pad0[4];
    float *p;
} Ctx;

extern float sqrtf(float);
extern float G_UpVector[3];
extern int GU_ClampToFloor__FP4VEC3fPfb(float *v, int a, int b, float f);

static __inline__ void Cross(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void NormalizeXZ(float *v)
{
    float l = v[0] * v[0] + v[2] * v[2];
    float n;

    if (!(l < 9.5367431640625e-07f)) {
        n = sqrtf(l);
        l = 1.0f / n;
        v[0] = l * v[0];
        v[2] = l * v[2];
    }
}

static __inline__ void Normalize3(float *v)
{
    float l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float scale;

    if (!(l < 9.5367431640625e-07f)) {
        scale = 1.0f / sqrtf(l);
        v[0] = v[0] * scale;
        v[1] = v[1] * scale;
        v[2] = v[2] * scale;
    }
}

static __inline__ void Copy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void PathFollow_Setup__FP10PathFollowP7MATRIX4PC5Curve(Head *h, float *m, Ctx *c)
{
    h->w0 = 0;
    h->w4 = 0;
    Copy(m + 12, c->p);
    {
        float *p = c->p;
        float *f = m + 8;

        f[0] = p[4] - p[0];
        f[2] = p[6] - p[2];
    }
    m[9] = 0.0f;
    NormalizeXZ(m + 8);
    Cross(m, G_UpVector, m + 8);
    m[3] = 0.0f;
    Normalize3(m);
    Cross(m + 4, m + 8, m);
    m[7] = 0.0f;
    h->b8 = 1;
    GU_ClampToFloor__FP4VEC3fPfb(m + 12, 0, 1, 0.2f);
}

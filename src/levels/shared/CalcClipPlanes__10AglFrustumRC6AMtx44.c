/* CalcClipPlanes__10AglFrustumRC6AMtx44 -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the six clip planes of the view volume of a projection matrix: left, right, top, bottom,
 * near and far, each scaled to a normal of length one.
 */

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef struct AVec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec4;

typedef struct AMtx44 {
    AVec4 r[4];
} AMtx44;

typedef struct AglFrustum {
    AVec4 planes[6];                /* 0x00 */
} AglFrustum;

extern AVec4 *Mul__5AVec4f(AVec4 *self, float scale);

void CalcClipPlanes__10AglFrustumRC6AMtx44(AglFrustum *self, const AMtx44 *m)
{
    int i;

    self->planes[0].x = m->r[0].w + m->r[0].x;
    self->planes[0].y = m->r[1].w + m->r[1].x;
    self->planes[0].z = m->r[2].w + m->r[2].x;
    self->planes[0].w = m->r[3].w + m->r[3].x;
    self->planes[1].x = m->r[0].w - m->r[0].x;
    self->planes[1].y = m->r[1].w - m->r[1].x;
    self->planes[1].z = m->r[2].w - m->r[2].x;
    self->planes[1].w = m->r[3].w - m->r[3].x;
    self->planes[2].x = m->r[0].w - m->r[0].y;
    self->planes[2].y = m->r[1].w - m->r[1].y;
    self->planes[2].z = m->r[2].w - m->r[2].y;
    self->planes[2].w = m->r[3].w - m->r[3].y;
    self->planes[3].x = m->r[0].w + m->r[0].y;
    self->planes[3].y = m->r[1].w + m->r[1].y;
    self->planes[3].z = m->r[2].w + m->r[2].y;
    self->planes[3].w = m->r[3].w + m->r[3].y;
    self->planes[4].x = m->r[0].z;
    self->planes[4].y = m->r[1].z;
    self->planes[4].z = m->r[2].z;
    self->planes[4].w = m->r[3].z;
    self->planes[5].x = m->r[0].w - m->r[0].z;
    self->planes[5].y = m->r[1].w - m->r[1].z;
    self->planes[5].z = m->r[2].w - m->r[2].z;
    self->planes[5].w = m->r[3].w - m->r[3].z;
    for (i = 0; i < 6; i++) {
        AVec4 *plane = &self->planes[i];

        Mul__5AVec4f(plane, EeRsqrt(1.0f, EeDot3(plane->x, plane->y, plane->z, plane->x, plane->y, plane->z)));
    }
}

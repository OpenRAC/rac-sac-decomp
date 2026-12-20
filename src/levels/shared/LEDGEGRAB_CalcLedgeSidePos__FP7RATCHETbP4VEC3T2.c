/* LEDGEGRAB_CalcLedgeSidePos__FP7RATCHETbP4VEC3T2 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes two positions from the ratchet: its position raised by 0.7 plus
 * 0.3 of its offset vector, then plus or minus half of its direction.
 */

typedef struct RATCHET {
    float d[3];          /* 0x00 direction */
    char pad0[0x30 - 12];
    float pos[3];        /* 0x30 position */
    char pad1[0xC50 - 0x3C];
    float e[3];          /* 0xC50 offset vector */
} RATCHET;

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void Add3(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ void Scale3(float *d, float *v, float s)
{
    d[0] = s * v[0];
    d[1] = s * v[1];
    d[2] = s * v[2];
}

void LEDGEGRAB_CalcLedgeSidePos__FP7RATCHETbP4VEC3T2(RATCHET *self, int flag, float *p, float *q)
{
    float s = 0.5f;
    float a[3];
    float b[3];

    Copy3(p, self->pos);
    p[1] += 0.7f;
    if (flag)
        s = -s;
    Scale3(a, self->d, s);
    Scale3(b, self->e, 0.3f);
    Add3(p, p, b);
    Add3(q, p, a);
}

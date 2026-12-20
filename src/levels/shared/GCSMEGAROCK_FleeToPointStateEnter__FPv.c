/* GCSMEGAROCK_FleeToPointStateEnter__FPv -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the flee-to-point state: transforms the record's point into world
 * space, moves the object 200 units along the offset from its position
 * (straight up when the offset is degenerate), copies the record height and
 * clears the state words.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10FA28.c.
 */

typedef struct Rec {
    char pad_00[0x44];
    float f44;                  /* 0x44 */
    float vec48[3];             /* 0x48 */
} Rec;

typedef struct Obj {
    char pad_00[0x18];
    int w18;                    /* 0x18 */
    float f1C;                  /* 0x1C */
    float pos20[3];             /* 0x20 */
    char pad_2c[0x1A0];
    float pos1CC[3];            /* 0x1CC */
    char pad_1d8[0x3CC];
    Rec *rec_5A4;               /* 0x5A4 */
    char pad_5a8[0x3C4];
    int w96C;                   /* 0x96C */
} Obj;

extern float sqrtf(float x);
extern char D_L24_003A3078[];

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(float *out, const void *m, const float *v);

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static __inline__ unsigned char Scaled(float *out, float *d, float scale)
{
    float len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    float k;

    if (len2 < 9.5367431640625e-7f) {
        return 0;
    }
    k = scale / sqrtf(len2);
    out[0] = k * d[0];
    out[1] = k * d[1];
    out[2] = k * d[2];
    return 1;
}

void GCSMEGAROCK_FleeToPointStateEnter__FPv(Obj *o)
{
    float v[3];
    float d[3];
    float w[3];
    Rec *r = o->rec_5A4;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(v, D_L24_003A3078, r->vec48);
    Sub3(d, v, o->pos1CC);
    if (!Scaled(w, d, 200.0f)) {
        w[0] = 0.0f;
        w[1] = 200.0f;
        w[2] = 0.0f;
    }
    Add3(o->pos20, o->pos1CC, w);
    o->w18 = 0;
    o->f1C = r->f44;
    o->w96C = 0;
}

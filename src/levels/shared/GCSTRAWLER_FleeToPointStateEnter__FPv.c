/* GCSTRAWLER_FleeToPointStateEnter__FPv -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enter handler for the flee-to-point state: maps a reference vector through a
 * matrix, takes the offset from the stored point, scales it to 200 units (straight
 * up when the offset is degenerate), sets the object position, clears its mode word,
 * copies the spec height and starts the turret sub-object.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10FA28.c.
 */
typedef struct GcsStrawler {
    char pad00[0x18];
    int w18;                 /* 0x18 */
    float f1C;               /* 0x1C */
    float pos20[3];          /* 0x20 */
    char pad2C[0xA4];        /* 0x2C */
    float pos0D0[3];         /* 0xD0 */
    char padDC[0x1D8];       /* 0xDC */
    char turret2B4[0x90];    /* 0x2B4 */
    char *spec344;           /* 0x344 */
    char pad348[0x130];      /* 0x348 */
    int w478;                /* 0x478 */
} GcsStrawler;

extern float sqrtf(float x);
extern char D_L24_003A3078[];

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(float *out, char *m, float *in);
extern void GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(char *turret, char *cfg, int enable);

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

void GCSTRAWLER_FleeToPointStateEnter__FPv(void *self)
{
    GcsStrawler *o = (GcsStrawler *)self;
    char *spec = o->spec344;
    float v[3];
    float d[3];
    float w[3];

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(v, D_L24_003A3078, (float *)(spec + 0x44));
    Sub3(d, v, o->pos0D0);
    if (!Scaled(w, d, 200.0f)) {
        w[0] = 0.0f;
        w[1] = 200.0f;
        w[2] = 0.0f;
    }
    Add3(o->pos20, o->pos0D0, w);
    o->w18 = 0;
    o->f1C = *(float *)(spec + 0x40);
    GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(o->turret2B4, o->spec344 + 0x5C, 1);
    o->w478 = 0;
}

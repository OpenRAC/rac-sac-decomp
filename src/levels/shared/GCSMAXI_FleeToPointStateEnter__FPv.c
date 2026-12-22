/* GCSMAXI_FleeToPointStateEnter__FPv -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enter handler for the flee-to-point state: maps a reference vector through a
 * matrix, takes the offset from the stored point, scales it to 200 units (straight
 * up when the offset is degenerate), sets the object position, clears its mode word,
 * copies the spec height and starts the turret sub-object.
 */

typedef struct GcsMaxi {
    char pad00[0x18];
    int w18;                 /* 0x18 */
    float f1C;               /* 0x1C */
    float pos20[3];          /* 0x20 */
    char pad2C[0x34];        /* 0x2C */
    float pos060[3];         /* 0x60 */
    char pad6C[0x1D8];       /* 0x6C */
    char turret244[0x90];    /* 0x244 */
    char *spec2D4;           /* 0x2D4 */
    char pad2D8[0x130];      /* 0x2D8 */
    int w408;                /* 0x408 */
} GcsMaxi;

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

void GCSMAXI_FleeToPointStateEnter__FPv(void *self)
{
    GcsMaxi *o = (GcsMaxi *)self;
    char *spec = o->spec2D4;
    float v[3];
    float d[3];
    float w[3];

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(v, D_L24_003A3078, (float *)(spec + 0x40));
    Sub3(d, v, o->pos060);
    if (!Scaled(w, d, 200.0f)) {
        w[0] = 0.0f;
        w[1] = 200.0f;
        w[2] = 0.0f;
    }
    Add3(o->pos20, o->pos060, w);
    o->w18 = 0;
    o->f1C = *(float *)(spec + 0x3C);
    GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(o->turret244, o->spec2D4 + 0x58, 1);
    o->w408 = 0;
}

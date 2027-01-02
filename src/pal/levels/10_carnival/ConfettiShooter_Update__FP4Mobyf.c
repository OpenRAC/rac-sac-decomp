/* ConfettiShooter_Update__FP4Mobyf -- 344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Every two to four seconds shoots a cone of confetti out of the object, tilted sideways
 * by up to 35 degrees at random.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x30];
    float timer;                    /* 0x70 */
} Moby;

typedef struct Confetti_ConeEmitter {
    VEC3 pos;                       /* 0x00 */
    float field_0C;                 /* 0x0C */
    float field_10;                 /* 0x10 */
    VEC3 dir;                       /* 0x14 */
    float minCos;                   /* 0x20 */
    const void *config;             /* 0x24 */
    const void *colors;             /* 0x28 */
    int colorCount;                 /* 0x2C */
} Confetti_ConeEmitter;

extern int D_L10_0026D3D0;
extern char D_L10_0026D3D8[];
extern char D_L10_002ADC00[];

extern int rand(void);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void EmitParticles__FiPC20Confetti_ConeEmitteriff(int system, const Confetti_ConeEmitter *emitter, int count, float a, float b);

#define DEG(x) ((x) * 3.1415927f / 180.0f)

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Random number between min and max. */
static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return (float)rand() * 4.6566129e-10f * range + min;
}

void ConfettiShooter_Update__FP4Mobyf(Moby *moby, float dt)
{
    moby->timer -= 1.0f / 25.0f;
    if (moby->timer <= 0.0f) {
        Confetti_ConeEmitter emitter;
        float tilt;

        Copy(&emitter.pos, &moby->pos);
        tilt = RandRange(DEG(-35.0f), DEG(35.0f));
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&emitter.dir, (const VEC3 *)&moby->forward, (VEC3 *)&moby->up, tilt);
        emitter.field_0C = 0.0f;
        emitter.field_10 = 0.0f;
        emitter.minCos = 0.85f;
        emitter.config = D_L10_0026D3D8;
        emitter.colors = D_L10_002ADC00;
        emitter.colorCount = 6;
        EmitParticles__FiPC20Confetti_ConeEmitteriff(D_L10_0026D3D0, &emitter, 50, 0.0f, 0.0f);
        moby->timer = RandRange(2.0f, 4.0f);
    }
}

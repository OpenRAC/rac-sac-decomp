/* Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches a moby into a knockback, starts its launch animation and remembers the
 * height it started from.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct KnockbackData {
    char pad_00[0x1C];
    float startHeight;              /* 0x1C */
} KnockbackData;

typedef struct LaunchAnims {
    unsigned char launch;           /* 0x00 */
    unsigned char idle;             /* 0x01 */
    unsigned char land;             /* 0x02 */
    unsigned char blend;            /* 0x03, hundredths of a second */
} LaunchAnims;

extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(KnockbackData *launch, const Moby *matrix, float a2, float a3,
                                                               const VEC4 *a4, const VEC4 *a5, Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void StartLaunchAnim(Moby *moby, unsigned char *animState, LaunchAnims anims)
{
    *animState = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anims.launch, (float)anims.blend * 0.01f, 0, 1, 0.0f);
}

void Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(KnockbackData *self, Moby *moby, float a2, float a3,
                                                                           const VEC4 *a4, const VEC4 *a5, Moby *source,
                                                                           unsigned char *animState, LaunchAnims anims)
{
    Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(self, moby, a2, a3, a4, a5, source);
    if (animState != 0 && moby != 0)
        StartLaunchAnim(moby, animState, anims);
    self->startHeight = moby->pos.y;
}

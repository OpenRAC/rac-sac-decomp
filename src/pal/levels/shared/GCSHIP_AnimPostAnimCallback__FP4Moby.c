/* GCSHIP_AnimPostAnimCallback__FP4Moby -- 484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Places the ship's two weapon mounts on their bones after animation, fires
 * the rockets whose cue passed this frame and draws the laser.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[3]; VEC3 pos; float w; } MATRIX4;
typedef struct MATRIX43 { VEC3 row[3]; VEC3 pos; } MATRIX43;

typedef struct GCSHIP_State {
    char pad_00[0x4C];
    int effectCallbacks[1];                 /* 0x4C */
} GCSHIP_State;

typedef struct AnimSub {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} AnimSub;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x08];
    AnimSub *sub;                           /* 0x48 */
    char pad_4C[0x0C];
    GCSHIP_State *state;                    /* 0x58 */
} Moby;

typedef struct VTableEntry {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    int (*call)(void *self);                /* 0x04 */
} VTableEntry;

typedef struct ShipEffect {
    VTableEntry *vtable;                    /* 0x00 */
} ShipEffect;

typedef struct WeaponMount {
    MATRIX43 world;                         /* 0x00 */
    MATRIX43 offset;                        /* 0x30 */
    char pad_60[0x68];
} WeaponMount;

typedef struct GCSHIP {
    char pad_000[0x68];
    ShipEffect *effect;                     /* 0x068 */
    char pad_06C[0x188];
    Moby *laser;                            /* 0x1F4 */
    WeaponMount mounts[2];                  /* 0x1F8 */
} GCSHIP;

typedef struct MountInfo {
    int bone;                               /* 0x00 */
    char pad_04[0x14];
} MountInfo;

typedef struct RocketCue {
    float time;                             /* 0x00 */
    char pad_04[0x10];
} RocketCue;

extern GCSHIP g_gcship;
extern MountInfo D_L24_0025C918[2];
extern RocketCue D_L24_0025C8F0[2];
extern int D_L24_00227578;

extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);
extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(Moby *moby, unsigned int bone, int flag);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, MATRIX4 *src);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, MATRIX43 *a, MATRIX43 *b);
extern int GCSHIP_AnimGetActive__Fv(void);
extern float GCSHIP_AnimGetTime__Fv(void);
extern void GCSHIP_FireRocket__FPC4Mobyi(Moby *moby, int index);
extern void GCLASER_Draw__FP4Moby(Moby *laser);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int t);
extern void DEBUGDRAW_DrawAxes__FPC7MATRIX4fbN22(MATRIX4 *matrix, float size, int x, int y, int z);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GCSHIP_AnimPostAnimCallback__FP4Moby(Moby *moby)
{
    int i;

    g_gcship.effect->vtable[7].call((char *)g_gcship.effect + g_gcship.effect->vtable[7].delta);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&moby->state->effectCallbacks, moby);

    for (i = 0; i < 2; i++) {
        MATRIX43 bone;
        MATRIX4 *source = ANIM_GetBoneMatrix__FPC4MobyUib(moby, D_L24_0025C918[i].bone, 1);

        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&bone, source);
        CopyVector(&bone.pos, &source->pos);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&g_gcship.mounts[i].world, &g_gcship.mounts[i].offset, &bone);
    }

    if (GCSHIP_AnimGetActive__Fv() == 3) {
        float speed = moby->sub->speed;
        float start = GCSHIP_AnimGetTime__Fv();
        float end = start + speed * (1.0f / 25.0f);
        unsigned int rocket;

        for (rocket = 0; rocket < 2; rocket++) {
            float time = D_L24_0025C8F0[rocket].time;

            if (start <= time && time < end)
                GCSHIP_FireRocket__FPC4Mobyi(moby, rocket);
        }
    }

    GCLASER_Draw__FP4Moby(g_gcship.laser);
    if (D_L24_00227578 != -1) {
        MATRIX4 axes;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &axes, D_L24_00227578, 1, 0);
        DEBUGDRAW_DrawAxes__FPC7MATRIX4fbN22(&axes, 1.0f, 1, 1, 1);
    }
}

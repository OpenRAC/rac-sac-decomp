/* Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a moby one step along its knockback, lets the configured callback restrict
 * the new position, and returns whether the knockback has ended.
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

typedef struct KnockbackConfig {
    float gravity;                  /* 0x00 */
    void (*restrictPos)(void *data, Moby *moby, const VEC3 *previous, KnockbackData *knockback); /* 0x04 */
} KnockbackConfig;

extern int Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(KnockbackData *launch, Moby *moby, float gravity,
                                                                unsigned char *animState, LaunchAnims anims);
extern int Launch_Update__FP6LaunchP7MATRIX4f(KnockbackData *launch, Moby *moby, float gravity);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(KnockbackData *self, const KnockbackConfig *config,
                                                                                    Moby *moby, void *data,
                                                                                    unsigned char *animState, LaunchAnims anims)
{
    VEC3 previous;
    int done;

    CopyPosition(&previous, &moby->pos);
    if (animState != 0) {
        LaunchAnims copy = anims;

        done = Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(self, moby, config->gravity, animState, copy);
    }
    else
        done = Launch_Update__FP6LaunchP7MATRIX4f(self, moby, config->gravity);
    config->restrictPos(data, moby, &previous, self);
    MOBY_Moved__FP4Moby(moby);
    return done;
}

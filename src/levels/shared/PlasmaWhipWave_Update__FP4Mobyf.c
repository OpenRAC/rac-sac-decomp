/* PlasmaWhipWave_Update__FP4Mobyf -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the wave and the points of its line forward, leaves fire between the
 * points and tests for hits. The wave is destroyed when its time is up.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct WaveState {
    char pad_00[0x64];
    VEC3 points[10];                        /* 0x64 */
} WaveState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    WaveState *state;                       /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PlasmaWhipWave_AddFire__FPC4VEC3T0(const VEC3 *from, const VEC3 *to);
extern void PlasmaWhipWave_Collision__FP4Moby(Moby *moby);

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

void PlasmaWhipWave_Update__FP4Mobyf(Moby *moby, float dt)
{
    WaveState *state = moby->state;
    int i;

    moby->timer -= 1.0f;
    if (moby->timer <= 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    for (i = 0; i < 10; i++) {
        AddTo(&state->points[i], (VEC3 *)&moby->matrix.up);
        if (i != 0) {
            PlasmaWhipWave_AddFire__FPC4VEC3T0(&state->points[i - 1], &state->points[i]);
        }
    }
    AddTo((VEC3 *)&moby->matrix.pos, (VEC3 *)&moby->matrix.up);
    PlasmaWhipWave_Collision__FP4Moby(moby);
}

/* FlatShockWave_CollideWithTarget__FP4Mobyi -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an enemy target stands in the ring of the shock wave and
 * below its top.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WaveConfig {
    float duration;                     /* 0x00 */
    char pad_04[0x24];
    float startScale;                   /* 0x28 */
    float endScale;                     /* 0x2C */
    char pad_30[0x14];
    float height;                       /* 0x44 */
    float innerRatio;                   /* 0x48 */
} WaveConfig;

typedef struct WaveState {
    char pad_00[0x230];
    const WaveConfig *config;           /* 0x230 */
    char pad_234[4];
    float thickness;                    /* 0x238 */
} WaveState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                 /* 0x45 */
    unsigned char phase;                /* 0x46 */
    char pad_47[0x11];
    WaveState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
} Moby;

extern float FlatShockWave_GetCurScale__FP4Moby(Moby *self);
extern float FlatShockWave_GetInnerRadius__FP4Mobyf(Moby *self, float scale);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int FlatShockWave_CollideWithTarget__FP4Mobyi(Moby *self, int index)
{
    const WaveConfig *config = self->state->config;
    float outer = FlatShockWave_GetCurScale__FP4Moby(self);
    float inner = FlatShockWave_GetInnerRadius__FP4Mobyf(self, outer);
    const VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(index);
    const VEC3 *pos = &self->pos;
    float distance = DistanceSquaredXZ(pos, target);
    float height = config->height;

    if (distance <= outer * outer && distance >= inner * inner && target->y - pos->y < height)
        return 1;
    return 0;
}

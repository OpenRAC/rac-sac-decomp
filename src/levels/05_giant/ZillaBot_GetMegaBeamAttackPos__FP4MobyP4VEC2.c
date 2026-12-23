/* ZillaBot_GetMegaBeamAttackPos__FP4MobyP4VEC2 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point around the arena centre for the mega beam and keeps
 * it outside the blocked area.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct ZillaBotParams {
    char pad_00[0x30];
    const Moby *blockers;   /* 0x30 */
} ZillaBotParams;

typedef struct ZillaBotState {
    char pad_000[0x12C];
    VEC2 megaBeamTarget;    /* 0x12C */
} ZillaBotState;

struct Moby {
    char pad_00[0x54];
    ZillaBotParams *params; /* 0x54 */
    ZillaBotState *state;   /* 0x58 */
};

extern VEC2 D_L05_00238EE8;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *moby, VEC4 *point);

static __inline__ float RandomRange(float min, float max)
{
    return rand() * (1.0f / 2147483648.0f) * (max - min) + min;
}

static __inline__ float RandomPolar(VEC2 *dir, float min, float max)
{
    float angle = rand() * (1.0f / 2147483648.0f) * 2.0f * 3.14159274f;

    dir->x = cosf(angle);
    dir->y = sinf(angle);
    return RandomRange(min, max);
}

void ZillaBot_GetMegaBeamAttackPos__FP4MobyP4VEC2(Moby *self, VEC2 *out)
{
    ZillaBotParams *params = self->params;
    ZillaBotState *state = self->state;
    VEC2 dir;
    VEC4 point;
    float minDistance = 0.0f;
    float maxDistance = 10.0f;
    float distance = RandomPolar(&dir, minDistance, maxDistance);

    point.x = D_L05_00238EE8.x + dir.x * distance;
    point.y = 0.5f;
    point.z = D_L05_00238EE8.y + dir.y * distance;
    point.w = 0.0f;
    TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(params->blockers, &point);
    state->megaBeamTarget.x = point.x;
    state->megaBeamTarget.y = point.z;
}

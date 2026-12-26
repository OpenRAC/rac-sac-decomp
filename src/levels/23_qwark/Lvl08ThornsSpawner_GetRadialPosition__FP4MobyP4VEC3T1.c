/* Lvl08ThornsSpawner_GetRadialPosition__FP4MobyP4VEC3T1 -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a place for thorns on a random spot of a ring around the center of the
 * spawner: keeps the spot out of the closed areas and puts it on the ground. After five
 * tries without ground gives the place of the target.
 *
 * As in the retail code, the spot is tested against the area of the spawner but the answer is not used, and the spot is
 * cleared first although each of its components is set before it is read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;
typedef struct Trigger Trigger;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

typedef struct ThornsParams {
    const Trigger *area;                    /* 0x00 */
    const Moby *closed;                     /* 0x04 */
} ThornsParams;

typedef struct ThornsState {
    char pad_00[0x0C];
    VEC3 center;                            /* 0x0C */
} ThornsState;

struct Moby {
    char pad_00[0x54];
    ThornsParams *params;                   /* 0x54 */
    ThornsState *state;                     /* 0x58 */
};

extern const VEC3 G_UpVector;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void *memset(void *dst, int value, unsigned int size);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *collection, VEC4 *pos);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC4 *pos);

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info,
    const VEC4 *pos, float length, int include, int exclude);

extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);

static __inline__ void ClearPoint(VEC4 *out)
{
    memset(out, 0, sizeof(*out));
    out->w = 1.0f;
}

static __inline__ float RandomFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float range)
{
    return RandomFloat() * range + low;
}

typedef struct VEC2 {
    float x, y;
} VEC2;

static __inline__ void RandomDirection(VEC2 *out)
{
    float angle = RandomFloat() * 2.0f * 3.1415927f;

    out->x = cosf(angle);
    out->y = sinf(angle);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void PlaceOnRing(VEC4 *out, const VEC3 *center, const VEC2 *direction, float radius)
{
    out->x = center->x + direction->x * radius;
    out->z = center->z + direction->y * radius;
}

void Lvl08ThornsSpawner_GetRadialPosition__FP4MobyP4VEC3T1(Moby *moby, VEC3 *outPos, VEC3 *outNormal)
{
    VEC4 pos;
    VEC2 direction;
    CollSurfaceInfo info;
    float distance;
    ThornsState *state = moby->state;
    ThornsParams *params = moby->params;
    unsigned int i;

    ClearPoint(&pos);
    for (i = 0; i < 5; i++) {
        float radius;

        RandomDirection(&direction);
        radius = RandomRange(0.25f, 1.75f);
        PlaceOnRing(&pos, &state->center, &direction, radius);
        pos.y = state->center.y + 0.5f;
        if (params->closed)
            TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(params->closed, &pos);
        TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->area, &pos);
        if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &pos, 5.0f, 0x69, 0)) {
            pos.y -= distance;
            Copy(outPos, (const VEC3 *)&pos);
            Copy(outNormal, &info.normal);
            return;
        }
    }
    Copy(outPos, GAMETARGET_GetTargetPos__Fv());
    Copy(outNormal, &G_UpVector);
}

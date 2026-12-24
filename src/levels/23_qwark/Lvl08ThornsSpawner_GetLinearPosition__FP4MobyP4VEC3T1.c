/* Lvl08ThornsSpawner_GetLinearPosition__FP4MobyP4VEC3T1 -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the ground position and normal of the next thorn on the line between the
 * spawner's two end points; returns 0 when there is no ground below.
 * As in the retail code, the whole point is cleared first and its x, y and z are
 * then overwritten.
 * It also tests the point against the trigger without using the result.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    void *params;        /* 0x54 */
    void *state;         /* 0x58 */
} Moby;

typedef struct ThornSpawnerParams {
    const void *trigger; /* 0x00 */
    const Moby *clamp;   /* 0x04 */
} ThornSpawnerParams;

typedef struct ThornSpawnerState {
    VEC3 start; /* 0x00 */
    VEC3 end;   /* 0x0C */
} ThornSpawnerState;

extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *collection, VEC4 *point);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const void *pos, float length, int mask, int flags);

int Lvl08ThornsSpawner_GetLinearPosition__FP4MobyP4VEC3T1(Moby *moby, VEC3 *pos, VEC3 *normal)
{
    ThornSpawnerState *state = moby->state;
    ThornSpawnerParams *params = moby->params;
    VEC4 point = { 0.0f, 0.0f, 0.0f, 1.0f };
    CollSurfaceInfo info;
    float distance;
    float t = moby->phase * 0.2f;

    point.x = (state->end.x - state->start.x) * t + state->start.x;
    point.z = (state->end.z - state->start.z) * t + state->start.z;
    point.y = state->end.y + 0.5f;
    if (params->clamp != 0) {
        TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(params->clamp, &point);
    }
    TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &point);
    if (!MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &point, 5.0f, 0x69, 0)) {
        return 0;
    }
    point.y -= distance;
    pos->x = point.x;
    pos->y = point.y;
    pos->z = point.z;
    normal->x = info.normal.x;
    normal->y = info.normal.y;
    normal->z = info.normal.z;
    return 1;
}

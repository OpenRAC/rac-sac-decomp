/* IsValidShootPos__11CPShootWallPC4VEC3 -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a position is a good one to shoot the wall from: it lies inside
 * the trigger of the wall, and the world blocks the line to the target well
 * before the target itself.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    char pad_0C[0x4];
    struct Moby *moby; /* 0x10 */
    int type; /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct CollObject {
    char pad_00[0xC];
    unsigned short flags; /* 0x0C */
} CollObject;

typedef struct EnemyState {
    char pad_000[0x8];
    CollObject coll; /* 0x008 */
    char pad_016[0xFA];
    unsigned int target; /* 0x110 */
} EnemyState;

typedef struct WallParams {
    char pad_00[0x8];
    struct Trigger *trigger; /* 0x08 */
} WallParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x18];
    void *params; /* 0x54 */
    void *state; /* 0x58 */
} Moby;

typedef struct ShootWallData {
    Moby *wall; /* 0x00 */
} ShootWallData;

typedef struct Behavior {
    char pad_00[0xC];
    void *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} Behavior;

typedef struct CPShootWall {
    int unk_00;
    Behavior *behavior; /* 0x04 */
} CPShootWall;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Normalizes a vector and returns its former length. */
static __inline__ float Normalize(VEC3 *v)
{
    float len2;
    float length;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(len2);
    inv = 1.0f / length;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return length;
}

static __inline__ void DisableCollision(CollObject *coll)
{
    coll->flags |= 8;
}

static __inline__ void EnableCollision(CollObject *coll)
{
    coll->flags &= ~8;
}

int IsValidShootPos__11CPShootWallPC4VEC3(CPShootWall *self, const VEC3 *pos)
{
    ShootWallData *data = self->behavior->data;
    EnemyState *state = self->behavior->moby->state;
    VEC3 dir;
    CollSurfaceInfo info;
    float distance;
    float length;
    int valid;

    if (data->wall != 0
        && !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(((WallParams *)data->wall->params)->trigger, pos)) {
        return 0;
    }
    valid = 0;
    if (data->wall != 0) {
        Subtract(&dir, &data->wall->pos, pos);
    } else {
        Subtract(&dir, ENEMYTARGET_GetTargetPos__FUi(state->target), pos);
    }
    length = Normalize(&dir);
    DisableCollision(&state->coll);
    /* The game passes the direction as the origin of the ray and the position as its direction. */
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &dir, pos, length, 0x68, 0, 0, 0)
        && distance + 5.0f <= length) {
        valid = 1;
    }
    EnableCollision(&state->coll);
    return valid;
}

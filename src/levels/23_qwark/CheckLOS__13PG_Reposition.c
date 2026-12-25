/* CheckLOS__13PG_Reposition -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray from 0.35 above the owner to the target's aim position, with
 * the owner's own collision switched off meanwhile, and returns 1 when the
 * ray hits nothing; the result is a 64-bit value. The height of the start
 * point is written once as copied and once raised. The distance and the
 * surface that the ray test fills in are not read.
 */

typedef struct {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} __attribute__((aligned(16))) VEC3;

typedef struct {
    VEC3 normal;                /* 0x00 */
    void *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
} CollSurfaceInfo;

typedef struct {
    char pad_00[0x0C];
    unsigned short flags;       /* 0x0C */
} MobyColl;

typedef struct {
    char pad_00[0x08];
    MobyColl coll;              /* 0x08 */
    char pad_18[0x1C];
    unsigned int target;        /* 0x34 */
} EnemyState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_40[0x18];
    EnemyState *state;          /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} PG_Reposition;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void DisableCollision(MobyColl *coll)
{
    coll->flags |= 8;
}

static __inline__ void EnableCollision(MobyColl *coll)
{
    coll->flags &= ~8;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ long long IsRayClear(CollSurfaceInfo *info, const VEC3 *origin, const VEC3 *dir, float length)
{
    float distance = 0.0f;

    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, info, origin, dir, length, 0x68, 0, 0, 0)) {
        return 0;
    }
    return 1;
}

long long CheckLOS__13PG_Reposition(PG_Reposition *self)
{
    Moby *moby = self->machine->moby;
    EnemyState *state = moby->state;
    VEC3 origin;
    VEC3 dir;
    VEC3 aim;
    CollSurfaceInfo info;
    float length;
    long long clear;

    DisableCollision(&state->coll);
    Copy(&origin, &moby->pos);
    origin.y += 0.35f;
    ENEMYTARGET_GetAimPos__FUiP4VEC3(state->target, &aim);
    Subtract(&dir, &aim, &origin);
    length = Normalize(&dir);
    clear = IsRayClear(&info, &origin, &dir, length);
    EnableCollision(&state->coll);
    return clear;
}

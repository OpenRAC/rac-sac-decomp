/* Update__20CasinoGuard_Surprisef -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the enemy towards the player while it plays its surprise.
 *
 * As in the retail code, the height of the direction to the player is stored first and then overwritten with
 * zero.
 *
 * When a direction is too short, Normalize takes another one. The second call gives it the direction that
 * is already there, so that copy does nothing and the compiler removes it. The retail code shows it only
 * in the choice of two registers, which counts the uses of the old direction.
 */

typedef unsigned int u32;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct EnemyData {
    char pad_00[0x58];
    /* A direction that turns towards a wanted one with a bounded acceleration. */
    VEC4 dir;                               /* 0x58 */
    VEC4 target;
    VEC4 speed;
    float maxSpeed;
    float accel;
    float decel;
} EnemyData;

typedef struct EnemyMoby {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    EnemyData *data;                        /* 0x58 */
} EnemyMoby;

typedef struct StateMachine {
    char pad_00[0x10];
    EnemyMoby *moby;                        /* 0x10 */
} StateMachine;

typedef struct State {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} State;

extern float sqrtf(float x);
extern const VEC4 *ENEMYTARGET_GetTargetPos__FUi(u32 index);
extern void GU_AccelDescel2__FPffT0fff(float *value, float target, float *speed, float maxSpeed, float accel, float decel);
extern void Update__13BasicPlayAnimf(State *self, float dt);

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSq(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Takes another direction when the vector is too short. */
static __inline__ void Normalize(VEC4 *out, const VEC4 *v, const VEC4 *fallback)
{
    float lengthSq = LengthSq(v);

    if (lengthSq < 9.5367431640625e-07f) {
        Copy(out, fallback);
        return;
    }
    Scale(out, v, 1.0f / sqrtf(lengthSq));
}

static __inline__ void TurnTowards(VEC4 *dir, const VEC4 *target, VEC4 *speed, float maxSpeed, float accel, float decel)
{
    GU_AccelDescel2__FPffT0fff(&dir->x, target->x, &speed->x, maxSpeed, accel, decel);
    GU_AccelDescel2__FPffT0fff(&dir->y, target->y, &speed->y, maxSpeed, accel, decel);
    GU_AccelDescel2__FPffT0fff(&dir->z, target->z, &speed->z, maxSpeed, accel, decel);
}

void Update__20CasinoGuard_Surprisef(State *self, float dt)
{
    EnemyMoby *moby = self->machine->moby;
    EnemyData *data = moby->data;

    Sub(&data->target, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
    data->target.y = 0.0f;
    Normalize(&data->target, &data->target, &moby->forward);
    TurnTowards(&data->dir, &data->target, &data->speed, data->maxSpeed, data->accel, data->decel);
    Normalize(&moby->forward, &data->dir, &moby->forward);
    Cross(&moby->left, &moby->up, &moby->forward);
    Update__13BasicPlayAnimf(self, dt);
}

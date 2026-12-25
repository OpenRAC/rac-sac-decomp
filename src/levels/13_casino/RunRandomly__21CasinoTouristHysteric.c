/* RunRandomly__21CasinoTouristHysteric -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the tourist to a point two units away, in a random direction on the
 * side away from the player.
 * As in the retail code, the height difference is stored and then overwritten
 * with zero, that stored zero is read back for the test of away.x, and the
 * result of the call that sets the target is dropped.
 */

typedef struct Navigate Navigate;

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;                     /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct CasinoTouristHysteric {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} CasinoTouristHysteric;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int rand(void);
extern float sqrtf(float x);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

static __inline__ float RandomFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomFloat();
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float scale = length / Length(v);

    Scale(out, v, scale);
}

void RunRandomly__21CasinoTouristHysteric(CasinoTouristHysteric *self)
{
    VEC3 target;
    VEC3 away;
    float angle;
    Moby *moby;
    Navigate *navigate = self->machine->moby->navigate;

    Subtract(&away, &self->machine->moby->pos, &g_pActivePlayer->pos);
    away.y = 0.0f;
    if (away.x == away.y)
        away.x = 1.0f;
    angle = RandomRange(-1.57079637f, 1.57079637f);
    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&target, &away, angle);
    SetLength(&target, &target, 2.0f);
    moby = self->machine->moby;
    target.x += moby->pos.x;
    target.z += moby->pos.z;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target, 1);
}

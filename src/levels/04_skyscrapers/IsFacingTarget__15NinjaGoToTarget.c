/* IsFacingTarget__15NinjaGoToTarget -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the ninja looks at the target of the active player, seen from above.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;


typedef struct { float x, y; } VEC2;

typedef struct NinjaGoToTarget {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaGoToTarget;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;               /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const float D_L04_002CE2D0;
extern float sqrtf(float x);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

static __inline__ void GetDirection(VEC2 *out, const VEC3 *from, const VEC3 *to)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

/* Gives the vector the wanted length and returns the length it had. */
static __inline__ float SetLength(VEC2 *v, float wanted)
{
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = wanted / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

int IsFacingTarget__15NinjaGoToTarget(NinjaGoToTarget *self)
{
    const VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex);
    VEC2 dir;

    GetDirection(&dir, &self->machine->moby->pos, target);
    SetLength(&dir, 1.0f);
    return dir.x * self->machine->moby->forward.x + dir.y * self->machine->moby->forward.z >= D_L04_002CE2D0;
}

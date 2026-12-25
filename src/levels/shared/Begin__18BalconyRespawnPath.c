/* Begin__18BalconyRespawnPath -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the enemy to the point beside its balcony, one unit against the side
 * axis, and blends in the walk animation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;
typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct Moby {
    VEC3 right; /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;   /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x04];
    void *active;         /* 0x04 */
    char pad_08[0x04];
    void *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BalconyRespawnPath {
    char pad_00[0x04];
    StateMachine *machine;        /* 0x04 */
    char pad_08[0x04];
    Navigate *navigate;           /* 0x0C */
    const NavigateParams *params; /* 0x10 */
    unsigned int anim;            /* 0x14 */
    VEC3 target;                  /* 0x18 */
    const Moby *balcony;          /* 0x24 */
    unsigned char leaving;        /* 0x28 */
    unsigned char done;           /* 0x29 */
} BalconyRespawnPath;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ float Delta(float from, float to)
{
    return to - from;
}

static __inline__ void VectorFromTo(VEC3 *out, const VEC3 *from, const VEC3 *to)
{
    out->x = Delta(from->x, to->x);
    out->y = Delta(from->y, to->y);
    out->z = Delta(from->z, to->z);
}

void Begin__18BalconyRespawnPath(BalconyRespawnPath *self)
{
    Moby *moby = self->machine->moby;
    VEC3 start;

    VectorFromTo(&start, &self->balcony->right, &self->balcony->pos);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &start, 0);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->anim, 0.125f, 0, 1, 0.0f);
}

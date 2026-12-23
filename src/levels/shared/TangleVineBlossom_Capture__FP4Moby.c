/* TangleVineBlossom_Capture__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the breakables around a tangle vine blossom, then sends a vine to the
 * nearest creature the trap can hold, unless the blossom already has six vines
 * or is still waiting after the last one.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Content Content;
typedef struct Behavior Behavior;

typedef struct BehaviorVtbl {
    char pad_00[0x58];
    short canTrapDelta;             /* 0x58 */
    short canTrapIndex;
    int (*canTrap)(void *self);     /* 0x5C */
} BehaviorVtbl;

struct Behavior {
    char pad_00[8];
    const BehaviorVtbl *vtbl;       /* 0x08 */
};

typedef struct StateMachine {
    int unk_00;
    Behavior *active;               /* 0x04 */
} StateMachine;

typedef struct ContentVtbl {
    char pad_00[8];
    short getMachineDelta;          /* 0x08 */
    short getMachineIndex;
    StateMachine *(*getMachine)(void *self);    /* 0x0C */
} ContentVtbl;

/* The object behind a creature's moby. */
struct Content {
    int unk_00;
    const ContentVtbl *vtbl;        /* 0x04 */
};

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

typedef struct BlossomState {
    char pad_00[0x30];
    float radius;                   /* 0x30 */
    char pad_34[4];
    int vineCount;                  /* 0x38 */
    int delay;                      /* 0x3C */
} BlossomState;

typedef struct MobyCollResult {
    Moby *moby;                     /* 0x00 */
    float distance;                 /* 0x04 */
} MobyCollResult;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

#define MAX_VINES 6
#define MAX_FOUND 32

extern int D_L01_002ADD70[];

extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
    MobyCollResult *results, int max, const VEC3 *center, float radius, int include, int exclude, int flags,
    int category);
extern int TangleVine_IsTargeted__FP4Moby(Moby *moby);
extern Moby *TangleVine_Spawn__FP4MobyPC4VEC3T0(Moby *blossom, const VEC3 *pos, Moby *victim);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

static __inline__ void CopyPosition(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ Content *GetContent(const Moby *moby)
{
    Content *content = 0;

    if (moby->type->info->flags & 0x4000)
        content = moby->state;
    return content;
}

static __inline__ StateMachine *GetMachine(Content *content)
{
    return content->vtbl->getMachine((char *)content + content->vtbl->getMachineDelta);
}

static __inline__ int CanTrap(Behavior *behavior)
{
    return behavior->vtbl->canTrap((char *)behavior + behavior->vtbl->canTrapDelta);
}

void TangleVineBlossom_Capture__FP4Moby(Moby *self)
{
    BlossomState *state = self->state;
    VEC3 pos;
    MobyCollResult results[MAX_FOUND];
    int count;
    int i;

    if (state->vineCount >= MAX_VINES)
        return;
    if (--state->delay > 0)
        return;

    CopyPosition(&pos, &self->pos);
    pos.y -= 0.1f;
    GU_DamageBreakables__FPC4VEC3fUi(&self->pos, state->radius, 0);
    count = MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
        results, MAX_FOUND, &self->pos, 5.0f, 0xCA9, 0x881, 2, 0);
    for (i = 0; i < count; i++) {
        Moby *victim = results[i].moby;
        Content *content = GetContent(victim);

        if (content != 0) {
            StateMachine *machine = GetMachine(content);

            if (machine != 0 && machine->active != 0 && CanTrap(machine->active)
                && !TangleVine_IsTargeted__FP4Moby(victim)) {
                TangleVine_Spawn__FP4MobyPC4VEC3T0(self, &pos, victim);
                state->vineCount++;
                state->delay = D_L01_002ADD70[GADGET_GetData__FUi(13)->level];
                break;
            }
        }
    }
}

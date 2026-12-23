/* CanActivate__17ArenaAmoeboid_Bud -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The amoeboid may bud when enough of its child slots are free and the fire
 * projectile behaviour it derives from may start as well.
 */

#define MAX_BUDS 12

typedef struct Moby Moby;

typedef struct BudSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} BudSlot;

typedef struct AmoeboidState {
    BudSlot buds[MAX_BUDS];         /* 0x000 */
} AmoeboidState;

typedef struct BudderState {
    char pad_00[0x20];
    Moby *parent;                   /* 0x20 */
} BudderState;

typedef struct BudderParams {
    char pad_00[0x50];
    unsigned int budCount;          /* 0x50 */
} BudderParams;

struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboid_Bud {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ArenaAmoeboid_Bud;

extern int CanActivate__19ArenaFireProjectile(ArenaAmoeboid_Bud *self);

static __inline__ unsigned int CountBuds(const Moby *parent)
{
    const AmoeboidState *state = parent->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < MAX_BUDS; i++) {
        if (state->buds[i].moby != 0)
            count++;
    }
    return count;
}

/* There must be a free slot for every blob of one budding. */
static __inline__ int HasRoom(const Moby *parent, const BudderParams *params)
{
    return CountBuds(parent) <= MAX_BUDS - params->budCount;
}

static __inline__ int CanActivateBase(ArenaAmoeboid_Bud *self)
{
    return CanActivate__19ArenaFireProjectile(self) != 0;
}

unsigned char CanActivate__17ArenaAmoeboid_Bud(ArenaAmoeboid_Bud *self)
{
    Moby *moby = self->machine->moby;
    BudderState *state = moby->state;
    BudderParams *params = moby->params;
    int room = HasRoom(state->parent, params);
    long long canActivate = 0;

    if (room)
        canActivate = CanActivateBase(self);
    return canActivate;
}

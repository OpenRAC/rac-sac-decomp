/* Update__15MobyShockedType -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down every active electric shock effect. An effect whose time is over leaves its
 * moby and goes back to the free list; the others damage their moby and credit the
 * player's gadget with experience.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source); /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;                     /* 0x64 */
};

/* One virtual method: the adjustment of the object, then the code. */
typedef struct MobyShockedMethod {
    short delta;
    short index;
    int (*call)(void *self, Moby *moby);
} MobyShockedMethod;

typedef struct MobyShockedVTable {
    char pad_00[0x20];
    MobyShockedMethod detach;               /* 0x20 */
} MobyShockedVTable;

typedef struct MobyShocked {
    char pad_00[8];
    const MobyShockedVTable *vtable;        /* 0x08 */
    char pad_0C[0xBC];
    int time;                               /* 0xC8 */
    Moby *moby;                             /* 0xCC */
    Moby *source;                           /* 0xD0 */
    float damage;                           /* 0xD4 */
    int strength;                           /* 0xD8 */
    unsigned int gadget;                    /* 0xDC */
    PLAYER *player;                         /* 0xE0 */
    struct MobyShocked *next;               /* 0xE4 */
} MobyShocked;

typedef struct MobyShocked_actorList {
    MobyShocked *used;                      /* 0x00 */
    MobyShocked *free;                      /* 0x04 */
} MobyShocked_actorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    MobyShocked_actorList *list;            /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

extern ACTOR_Block *D_L01_003B31D0;
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int damage);

static __inline__ void DamageMoby(MobyShocked *shock)
{
    VEC3 pos;
    int damage;

    if (shock->moby == 0 || (shock->moby->flags & 8) || shock->damage == 0.0f || shock->moby->type == 0
        || shock->moby->type->damage == 0) {
        return;
    }
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(shock->moby, &pos, 0, 0);
    damage = shock->moby->type->damage(shock->moby, shock->damage, 0, shock->strength, &pos, 0, shock->source);
    if (shock->gadget != 0 && shock->player != 0) {
        GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(shock->player, shock->gadget, shock->moby, damage);
    }
}

static __inline__ void Detach(MobyShocked *self, Moby *moby)
{
    int (*call)(void *, Moby *) = self->vtable->detach.call;

    call((char *)self + self->vtable->detach.delta, moby);
}

void Update__15MobyShockedType(void *self)
{
    ACTOR_Block *block;

    for (block = D_L01_003B31D0; block != 0; block = block->next) {
        MobyShocked_actorList *list = block->list;
        int count = block->count;
        MobyShocked *previous = 0;
        MobyShocked *next;
        MobyShocked *shock = list->used;

        for (; shock != 0; shock = next) {
            next = shock->next;

            if (shock->time != 0) {
                if (--shock->time == 0) {
                    Detach(shock, shock->moby);
                    if (previous != 0) {
                        previous->next = next;
                    } else {
                        list->used = next;
                    }
                    count--;
                    shock->next = list->free;
                    list->free = shock;
                    continue;
                }
                DamageMoby(shock);
            }
            previous = shock;
        }
        block->count = count;
    }
}

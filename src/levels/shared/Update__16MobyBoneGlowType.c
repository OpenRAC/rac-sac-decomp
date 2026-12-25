/* Update__16MobyBoneGlowType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the time of every glow in use; one whose time ends is detached
 * from its moby and returned to the free list of its block. The result of the
 * detach method is not used.
 */

struct MobyBoneGlow;

/* One virtual method: the adjustment of the object, then the code. */
typedef struct MobyBoneGlowMethod {
    short delta;
    short index;
    int (*call)(void *self, void *moby);
} MobyBoneGlowMethod;

typedef struct MobyBoneGlowVTable {
    char pad_00[0x10];
    MobyBoneGlowMethod remove;              /* 0x10 */
    MobyBoneGlowMethod attach;              /* 0x18 */
    MobyBoneGlowMethod detach;              /* 0x20 */
} MobyBoneGlowVTable;

typedef struct MobyBoneGlow {
    char pad_00[0x8];
    const MobyBoneGlowVTable *vtable;       /* 0x08 */
    char pad_0C[0x48];
    unsigned int timeLeft;                  /* 0x54 */
    void *moby;                             /* 0x58 */
    struct MobyBoneGlow *next;              /* 0x5C */
} MobyBoneGlow;

typedef struct MobyBoneGlow_actorList {
    MobyBoneGlow *used;
    MobyBoneGlow *free;
} MobyBoneGlow_actorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[0x8];
    MobyBoneGlow_actorList *list;           /* 0x0C */
    unsigned int used;                      /* 0x10 */
} ACTOR_Block;

extern ACTOR_Block *D_L03_003DEF20;

void Update__16MobyBoneGlowType(void *self)
{
    ACTOR_Block *block;

    for (block = D_L03_003DEF20; block != 0; block = block->next) {
        MobyBoneGlow_actorList *list = block->list;
        MobyBoneGlow *previous = 0;
        MobyBoneGlow *glow = list->used;
        unsigned int used = block->used;

        while (glow != 0) {
            MobyBoneGlow *next = glow->next;

            if (glow->timeLeft != 0 && --glow->timeLeft == 0) {
                glow->vtable->detach.call((char *)glow + glow->vtable->detach.delta, glow->moby);
                if (previous != 0) {
                    previous->next = next;
                } else {
                    list->used = next;
                }
                used--;
                glow->next = list->free;
                list->free = glow;
            } else {
                previous = glow;
            }
            glow = next;
        }
        block->used = used;
    }
}

/* Update__15OrbnauticusType -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scrolls the texture of every Orbnauticus effect whose moby has its lowest flag bit
 * set, block by block. The number of effects in a block is read before its effects are visited and
 * written back unchanged afterwards.
 */

typedef struct OrbnauticusType OrbnauticusType;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct Orbnauticus {
    char pad_00[0x1C];
    Moby *moby;                     /* 0x1C */
    struct Orbnauticus *next;       /* 0x20 */
} Orbnauticus;

typedef struct ActorList {
    Orbnauticus *first;             /* 0x00 */
} ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[0x8];
    ActorList *list;                /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

extern ACTOR_Block *D_L15_0039E3A0;

extern void ScrollTex__11Orbnauticus(Orbnauticus *self);

static __inline__ int IsActive(const Orbnauticus *self)
{
    int active = 0;

    if (self->moby != 0) {
        active = self->moby->flags & 1;
    }
    return active;
}

void Update__15OrbnauticusType(OrbnauticusType *self)
{
    ACTOR_Block *block;

    for (block = D_L15_0039E3A0; block != 0; block = block->next) {
        Orbnauticus *effect = block->list->first;
        int count = block->count;

        while (effect != 0) {
            Orbnauticus *next = effect->next;

            unsigned char active = IsActive(effect);

            if (active) {
                ScrollTex__11Orbnauticus(effect);
            }
            effect = next;
        }
        block->count = count;
    }
}

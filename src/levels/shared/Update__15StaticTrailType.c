/* Update__15StaticTrailType -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates every active trail and moves the finished ones to the free list of
 * their block.
 */

typedef struct Moby Moby;

typedef struct StaticTrailVtable {
    char pad_00[0x18];
    short startDelta;           /* 0x18 */
    short startIndex;
    int (*start)(void *self, Moby *moby);
    short killDelta;            /* 0x20 */
    short killIndex;
    int (*kill)(void *self, Moby *moby);
    short updateDelta;          /* 0x28 */
    short updateIndex;
    void (*update)(void *self);
} StaticTrailVtable;

typedef struct StaticTrail {
    int unk_00;
    int unk_04;
    const StaticTrailVtable *vtable; /* 0x08 */
    unsigned char active;       /* 0x0C */
    char pad_0D[0x3];
    int unk_10;
    Moby *moby;                 /* 0x14 */
    float unk_18;               /* 0x18 */
    float emission;             /* 0x1C */
    int unk_20;
    struct StaticTrail *next;   /* 0x24 */
} StaticTrail;

typedef struct TrailLists {
    StaticTrail *used;          /* 0x00 */
    StaticTrail *free;          /* 0x04 */
} TrailLists;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;   /* 0x00 */
    char pad_04[0x8];
    TrailLists *lists;          /* 0x0C */
    int count;                  /* 0x10 */
} ACTOR_Block;

extern ACTOR_Block *D_L19_003C3790;     /* first block of trails */

void Update__15StaticTrailType(void *self)
{
    ACTOR_Block *block;

    for (block = D_L19_003C3790; block != 0; block = block->next) {
        TrailLists *lists = block->lists;
        StaticTrail *previous = 0;
        StaticTrail *trail = lists->used;
        int count = block->count;

        while (trail != 0) {
            StaticTrail *next = trail->next;

            if (!trail->active) {
                trail->vtable->kill((char *)trail + trail->vtable->killDelta, trail->moby);
                if (previous != 0) {
                    previous->next = next;
                } else {
                    lists->used = next;
                }
                trail->next = lists->free;
                lists->free = trail;
                count--;
            } else {
                trail->vtable->update((char *)trail + trail->vtable->updateDelta);
                previous = trail;
            }
            trail = next;
        }
        block->count = count;
    }
}

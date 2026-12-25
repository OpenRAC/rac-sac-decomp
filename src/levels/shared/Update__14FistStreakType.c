/* Update__14FistStreakType -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the lifetime of every streak down and gives the streaks that end back
 * to the free list of their block, after their effect is killed.
 * What the two virtual calls return is not used. The lifetime, already zero, is
 * cleared again after them.
 */

typedef struct Moby Moby;

typedef struct PAR_Group {
    char pad_00[0x28];
} PAR_Group;

typedef struct FistStreakConfig {
    int lifetime;                   /* 0x00 */
} FistStreakConfig;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*function)(void *self, Moby *moby);   /* 0x04 */
} VirtualEntry;

typedef struct FistStreak {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const VirtualEntry *vtable;     /* 0x08 */
    const FistStreakConfig *config; /* 0x0C */
    int time;                       /* 0x10 */
    int chop;                       /* 0x14 */
    int lifetime;                   /* 0x18 */
    Moby *moby;                     /* 0x1C */
    PAR_Group ribbon;               /* 0x20 */
    struct FistStreak *next;        /* 0x48 */
} FistStreak;

typedef struct FistStreakList {
    FistStreak *used;               /* 0x00 */
    FistStreak *free;               /* 0x04 */
} FistStreakList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    FistStreakList *list;           /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

extern ACTOR_Block *D_L01_003B2C30;

void Update__14FistStreakType(void *self)
{
    ACTOR_Block *block;

    for (block = D_L01_003B2C30; block != 0; block = block->next) {
        FistStreakList *list = block->list;
        FistStreak *previous = 0;
        int count = block->count;
        FistStreak *streak = list->used;

        while (streak != 0) {
            FistStreak *next = streak->next;

            if (streak->lifetime != 0 && --streak->lifetime == 0) {
                streak->vtable[4].function((char *)streak + streak->vtable[4].delta, streak->moby);
                streak->vtable[2].function((char *)streak + streak->vtable[2].delta, streak->moby);
                streak->lifetime = 0;
                if (previous != 0)
                    previous->next = next;
                else
                    list->used = next;
                streak->next = list->free;
                list->free = streak;
                count--;
            } else {
                previous = streak;
            }
            streak = next;
        }
        block->count = count;
    }
}

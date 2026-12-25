/* KillEffect__10FistStreakP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a streak go from its moby, ends it next frame and destroys its ribbon.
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

extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);

void KillEffect__10FistStreakP4Moby(FistStreak *self, Moby *moby)
{
    self->lifetime = 1;
    self->moby = 0;
    if (self->chop != -1)
        PAR_DestroyGroup__FP9PAR_Group(&self->ribbon);
}

/* FistStreak_Spawn__FP4MobyPC16FistStreakConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a fist streak from its troupe, constructs it and starts it on a moby.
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
    void (*function)(void *self, Moby *moby);   /* 0x04 */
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

typedef struct ACTOR_Troupe {
    char pad_00[0x18];
} ACTOR_Troupe;

extern const VirtualEntry _vt$10FistStreak[];
extern ACTOR_Troupe D_L01_003B2C28;
extern FistStreak *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, ACTOR_Troupe *troupe, int count);
extern void Spawn__10FistStreakP4MobyPC16FistStreakConfig(FistStreak *self, Moby *moby,
                                                          const FistStreakConfig *config);

/* Constructs a streak in the storage given, if there is any. */
static __inline__ FistStreak *Construct(FistStreak *self)
{
    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtable = _vt$10FistStreak;
        self->lifetime = 0;
    }
    return self;
}

void FistStreak_Spawn__FP4MobyPC16FistStreakConfig(Moby *moby, const FistStreakConfig *config)
{
    int emitted = 0;
    FistStreak *streak = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, &D_L01_003B2C28, 1);

    if (emitted != 0) {
        streak = Construct(streak);
        Spawn__10FistStreakP4MobyPC16FistStreakConfig(streak, moby, config);
    }
}

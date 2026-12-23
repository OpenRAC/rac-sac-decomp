/* VehicleSection_FirstPostReset__FP8MobyType -- 800 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds, for every vehicle section, the lists of ties, shrubs and mobys that
 * belong to it: counts them, allocates the lists and then fills them in.
 */

#define NUM_SECTIONS 31

typedef struct MobyType MobyType;

typedef struct Tie {
    char pad_00[0x60];
    unsigned char section;          /* 0x60 */
    char pad_61[3];
} Tie;

typedef struct Shrub {
    char pad_00[0x52];
    unsigned char section;          /* 0x52 */
    char pad_53[1];
} Shrub;

typedef struct Moby {
    char pad_00[0x7B];
    unsigned char section;          /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct UberBOG {
    char pad_00[0x1C];
    Shrub *shrubs;                  /* 0x1C */
    int numShrubs;                  /* 0x20 */
    char pad_24[8];
    Tie *ties;                      /* 0x2C */
    int numTies;                    /* 0x30 */
    char pad_34[0x10];
    Moby *mobys;                    /* 0x44 */
    int numMobys;                   /* 0x48 */
} UberBOG;

typedef struct SectionLists {
    Tie **ties;                     /* 0x00 */
    int numTies;                    /* 0x04 */
    Shrub **shrubs;                 /* 0x08 */
    int numShrubs;                  /* 0x0C */
    Moby **mobys;                   /* 0x10 */
    int numMobys;                   /* 0x14 */
} SectionLists;

extern UberBOG *G_UberBOG;
extern SectionLists D_L08_00322608[NUM_SECTIONS];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void *AllocList(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

void VehicleSection_FirstPostReset__FP8MobyType(MobyType *type)
{
    Tie *tie;
    Tie *tieEnd;
    Shrub *shrub;
    Shrub *shrubEnd;
    Moby *moby;
    Moby *mobyEnd;
    SectionLists *lists;
    SectionLists *listsEnd;

    tie = G_UberBOG->ties;
    tieEnd = tie + G_UberBOG->numTies;
    for (; tie != tieEnd; tie++) {
        if (tie->section != 0) {
            D_L08_00322608[tie->section - 1].numTies++;
        }
    }

    shrub = G_UberBOG->shrubs;
    shrubEnd = shrub + G_UberBOG->numShrubs;
    for (; shrub != shrubEnd; shrub++) {
        if (shrub->section != 0) {
            D_L08_00322608[shrub->section - 1].numShrubs++;
        }
    }

    moby = G_UberBOG->mobys;
    mobyEnd = moby + G_UberBOG->numMobys;
    for (; moby != mobyEnd; moby++) {
        if (moby->section != 0) {
            D_L08_00322608[moby->section - 1].numMobys++;
        }
    }

    listsEnd = &D_L08_00322608[NUM_SECTIONS];
    for (lists = D_L08_00322608; lists != listsEnd; lists++) {
        if (lists->numTies > 0) {
            lists->ties = AllocList(lists->numTies * sizeof(Tie *));
            lists->numTies = 0;
        }
        if (lists->numShrubs > 0) {
            /* Sized by the tie count, as in the original game. */
            lists->shrubs = AllocList(lists->numTies * sizeof(Shrub *));
            lists->numShrubs = 0;
        }
        if (lists->numMobys > 0) {
            lists->mobys = AllocList(lists->numMobys * sizeof(Moby *));
            lists->numMobys = 0;
        }
    }

    for (tie = G_UberBOG->ties; tie != tieEnd; tie++) {
        if (tie->section != 0) {
            SectionLists *l = &D_L08_00322608[tie->section - 1];
            l->ties[l->numTies] = tie;
            l->numTies++;
        }
    }

    for (shrub = G_UberBOG->shrubs; shrub != shrubEnd; shrub++) {
        if (shrub->section != 0) {
            SectionLists *l = &D_L08_00322608[shrub->section - 1];
            l->shrubs[l->numShrubs] = shrub;
            l->numShrubs++;
        }
    }

    for (moby = G_UberBOG->mobys; moby != mobyEnd; moby++) {
        if (moby->section != 0) {
            SectionLists *l = &D_L08_00322608[moby->section - 1];
            l->mobys[l->numMobys] = moby;
            l->numMobys++;
        }
    }
}

/* VehicleSection_PostReset__FP8MobyType -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Readies the vehicle sections after a reset: switches the collision of their ties
 * and shrubs off, activates the first section and, in one of the challenges, takes
 * sections of a group already passed out of the chain.
 */

#define NUM_SECTIONS 31

typedef struct MobyType MobyType;
typedef struct Shrub Shrub;
struct Moby;

typedef struct Tie {
    char pad_00[0x48];
    void *object;                   /* 0x48 */
} Tie;

typedef struct SectionParams {
    char pad_00[4];
    struct Moby *next;              /* 0x04 */
    char pad_08[4];
    unsigned char group;            /* 0x0C */
    char pad_0D;
    unsigned char isLast;           /* 0x0E */
} SectionParams;

typedef struct Moby {
    char pad_00[0x54];
    SectionParams *params;          /* 0x54 */
} Moby;

typedef struct SectionLists {
    Tie **ties;                     /* 0x00 */
    int numTies;                    /* 0x04 */
    Shrub **shrubs;                 /* 0x08 */
    int numShrubs;                  /* 0x0C */
    Moby **mobys;                   /* 0x10 */
    int numMobys;                   /* 0x14 */
} SectionLists;

extern unsigned char g_moby_firstInit;
extern SectionLists D_L08_00322608[NUM_SECTIONS];
extern Moby *D_L08_001F07F8;        /* section to start from */
extern Moby *D_L08_001F07FC;
extern Moby *D_L08_001F07F4;
extern unsigned char D_L08_001F0800;

extern void *memset(void *dst, int value, unsigned int size);
extern void VehicleSection_FirstPostReset__FP8MobyType(MobyType *type);
extern void VehicleSection_Activate__FP4MobyT0(Moby *section, Moby *previous);
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void TIE_DisableCollision__FP3Tie(Tie *tie);
extern void SHRUB_DisableCollision__FP5Shrub(Shrub *shrub);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

void VehicleSection_PostReset__FP8MobyType(MobyType *type)
{
    SectionLists *lists;
    SectionLists *listsEnd;

    if (g_moby_firstInit)
        VehicleSection_FirstPostReset__FP8MobyType(type);

    listsEnd = &D_L08_00322608[NUM_SECTIONS];
    for (lists = D_L08_00322608; lists != listsEnd; lists++) {
        Tie **tie;
        Tie **tieEnd;
        Shrub **shrub;
        Shrub **shrubEnd;

        tieEnd = lists->ties + lists->numTies;
        for (tie = lists->ties; tie != tieEnd; tie++) {
            Tie *t = *tie;

            TIE_DisableCollision__FP3Tie(t);
            if (t->object != 0)
                SetVisible__6ApeObjbT1(t->object, 0, 0);
        }
        shrubEnd = lists->shrubs + lists->numShrubs;
        for (shrub = lists->shrubs; shrub != shrubEnd; shrub++)
            SHRUB_DisableCollision__FP5Shrub(*shrub);
    }

    VehicleSection_Activate__FP4MobyT0(D_L08_001F07F8, 0);
    if (D_L08_001F07FC != 0) {
        D_L08_001F07F4 = D_L08_001F07FC;
        D_L08_001F0800 = 1;
    }

    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 2) {
        unsigned char passed[NUM_SECTIONS];
        Moby *section;
        SectionParams *params;
        SectionParams *previous;

        memset(passed, 0, sizeof(passed));
        section = D_L08_001F07F8;
        params = section->params;
        previous = 0;
        while (!params->isLast) {
            if (passed[params->group]) {
                previous->next = params->next;
            } else {
                passed[params->group] = 1;
                previous = params;
            }
            section = params->next;
            params = section->params;
        }
    }
}

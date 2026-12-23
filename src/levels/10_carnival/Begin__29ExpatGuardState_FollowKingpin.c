/* Begin__29ExpatGuardState_FollowKingpin -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts to follow the Kingpin: walks when he is moving, otherwise waits.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

struct Navigate;
struct GuardVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    struct Navigate *navigate;  /* 0x54 */
    struct GuardVars *vars;     /* 0x58 */
} Moby;

typedef struct GuardVars {
    char pad_00[0x24];
    Moby *kingpin;              /* 0x24 */
    char pad_28[0x28];
    VEC2 formationPos;          /* 0x50 */
    char pad_58[0x49];
    unsigned char unk_A1;       /* 0xA1 */
} GuardVars;

typedef struct FollowData {
    float waitTime;             /* 0x00 */
    unsigned int substate;      /* 0x04 */
} FollowData;

typedef struct StateOwner {
    char pad_00[0xC];
    FollowData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct ExpatGuardState_FollowKingpin {
    int unk_00;
    StateOwner *owner;          /* 0x04 */
} ExpatGuardState_FollowKingpin;

extern int Kingpin_CheckIfMoving__FP4Moby(Moby *kingpin);
extern void ChangeSubstate__29ExpatGuardState_FollowKingpinUi(ExpatGuardState_FollowKingpin *self, unsigned int substate);

void Begin__29ExpatGuardState_FollowKingpin(ExpatGuardState_FollowKingpin *self)
{
    GuardVars *vars = self->owner->moby->vars;

    vars->unk_A1 = 0;
    if (Kingpin_CheckIfMoving__FP4Moby(vars->kingpin))
        ChangeSubstate__29ExpatGuardState_FollowKingpinUi(self, 12);
    else
        ChangeSubstate__29ExpatGuardState_FollowKingpinUi(self, 13);
}

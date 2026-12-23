/* ChangeSubstate__29ExpatGuardState_FollowKingpinUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters a substate: 12 walks behind the Kingpin, 13 stops the navigation and
 * idles for a random time.
 */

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

typedef struct Navigate {
    int unk_00[2];
    float unk_08;               /* 0x08 */
    float unk_0C;               /* 0x0C */
    int unk_10[3];
    float unk_1C;               /* 0x1C */
    float unk_20;               /* 0x20 */
    float unk_24;               /* 0x24 */
} Navigate;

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

extern int rand(void);
extern void ExpatGuard_BlendToWalk__FP4Moby(Moby *moby);
extern void ExpatShared_InitIdleAnim__FP4Mobyf(Moby *moby, float blend);

/* Brings the navigation to a stop. */
static __inline__ void StopNavigate(Navigate *navigate)
{
    navigate->unk_1C = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    navigate->unk_08 = 0.0f;
    navigate->unk_0C = 0.0f;
}

static __inline__ float RandomRange(float base, float range)
{
    return rand() * (1.0f / 2147483648.0f) * range + base;
}

void ChangeSubstate__29ExpatGuardState_FollowKingpinUi(ExpatGuardState_FollowKingpin *self, unsigned int substate)
{
    Moby *moby = self->owner->moby;
    FollowData *data = self->owner->data;
    Navigate *navigate = moby->navigate;

    data->substate = substate;
    switch (substate) {
    case 12:
        ExpatGuard_BlendToWalk__FP4Moby(moby);
        break;
    case 13:
        StopNavigate(navigate);
        data->waitTime = RandomRange(10.0f, 10.0f);
        ExpatShared_InitIdleAnim__FP4Mobyf(moby, 0.3f);
        break;
    }
}

/* Begin__9CardShoot -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the card throwing state: plays its secondary animation, notes the
 * start time when the previous state was another one and creates the two
 * energy charge particle groups.
 */

typedef struct GDE_Animation {
    char pad_00[0x40];
} GDE_Animation;

typedef struct AnimSet {
    GDE_Animation *animations; /* 0x00 */
} AnimSet;

typedef struct ANIM_Instance {
    char pad_00[0x44];
    AnimSet *set;              /* 0x44 */
} ANIM_Instance;

typedef struct Sub {
    char pad_00[0x88];
    ANIM_Instance instance;    /* 0x88 */
} Sub;

typedef struct ANIM_Secondary {
    int unk_00;
} ANIM_Secondary;

typedef struct Henchbot {
    char pad_000[0x20];
    void *previousState;       /* 0x020 */
    char pad_024[0x100];
    int secondaryAnim;         /* 0x124 */
    ANIM_Secondary secondary;  /* 0x128 */
} Henchbot;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;       /* 0x46 */
    char pad_47[0x01];
    Sub *sub;                  /* 0x48 */
    char pad_4C[0x0C];
    Henchbot *state;           /* 0x58 */
} Moby;

typedef struct EnergyChargeGroup {
    char pad_00[0x28];
} EnergyChargeGroup;

typedef struct CardShootData {
    char pad_00[0x14];
    EnergyChargeGroup groups[2]; /* 0x14 */
} CardShootData;

typedef struct StateMachine {
    char pad_00[0x0C];
    CardShootData *data;       /* 0x0C */
    Moby *moby;                /* 0x10 */
} StateMachine;

typedef struct CardShoot {
    int unk_00;
    StateMachine *machine;     /* 0x04 */
    char pad_08[0x08];
    unsigned int startFrame;   /* 0x10 */
} CardShoot;

extern unsigned int g_frameCount;
extern const char D_L11_002C5CC0[];
extern int D_L11_00284EB4;
extern void ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(Moby *moby, ANIM_Secondary *secondary);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(GDE_Animation *animation, ANIM_Instance *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *moby, ANIM_Secondary *secondary, unsigned int anim, float time, float speed);
extern void Begin__15JOAT_Reposition(CardShoot *self);
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(EnergyChargeGroup *group, const void *config, int count);

static __inline__ void SnapSecondaryTo(Moby *moby, int anim)
{
    Henchbot *bot = moby->state;
    Sub *sub = moby->sub;

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(&sub->instance.set->animations[anim], &sub->instance);
    ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &bot->secondary, anim, 0.0f, -1.0f);
    bot->secondaryAnim = anim;
}

void Begin__9CardShoot(CardShoot *self)
{
    Moby *moby = self->machine->moby;
    CardShootData *data = self->machine->data;
    Henchbot *bot = moby->state;
    unsigned int i;

    moby->phase = 0;
    ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(moby, &bot->secondary);
    SnapSecondaryTo(moby, 12);
    if (bot->previousState != self) {
        self->startFrame = g_frameCount;
    }
    Begin__15JOAT_Reposition(self);
    for (i = 0; i < 2; i++) {
        EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(&data->groups[i], D_L11_002C5CC0, D_L11_00284EB4);
    }
}

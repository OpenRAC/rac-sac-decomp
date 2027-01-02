/* GetDesiredState__12TakeDownFail -- 304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves the failed takedown when a button was missed or the animation is
 * over; in the second case Klunk is damaged and the skill point for repeated
 * takedowns is counted.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct StealthTakeDownButtonData {
    unsigned char buttons[4];       /* 0x0 */
    float scale;                    /* 0x4 */
    unsigned char current;          /* 0x8 */
    unsigned char failed;           /* 0x9 */
    char pad_0A[6];
} StealthTakeDownButtonData;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct TakeDownFailData {
    AnimTranslator translator;          /* 0x00 */
    StealthTakeDownButtonData buttons;  /* 0x68 */
} TakeDownFailData;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    TakeDownFailData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x0 */
    StateMachine *machine;          /* 0x4 */
} State;

typedef struct KlunkParams {
    char pad_00[0x38];
    Moby *attacker;                 /* 0x38 */
} KlunkParams;

typedef struct KlunkStates {
    char pad_00[0x14];
    State recover;                  /* 0x14 */
    char pad_1C[0x28];
    State clankFail;                /* 0x44 */
} KlunkStates;

struct Moby {
    char pad_00[0x54];
    KlunkParams *params;            /* 0x54 */
    KlunkStates *state;             /* 0x58 */
};

typedef struct SkillPointData {
    char pad_00[0x8];
    unsigned char takeDowns;        /* 0x8 */
    char pad_09[3];
    unsigned char status;           /* 0xC */
} SkillPointData;

extern float D_L30_00298C44;
extern int G_levelId;
extern SkillPointData g_skillPointTempData;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *moby, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *attacker);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

State *GetDesiredState__12TakeDownFail(State *self)
{
    Moby *moby = self->machine->moby;
    TakeDownFailData *data = self->machine->data;
    KlunkStates *states = moby->state;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (data->buttons.current < 4 && time > D_L30_00298C44)
        return &states->clankFail;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        KlunkParams *params = moby->params;

        Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
            moby,
            ENEMYSTATS_GetAttackDamage__FUiUiUib(0xDD406F08, 0x03C1E82B, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
            2, 2, 0, 0, params->attacker);
        if (g_skillPointTempData.status > 0 && g_skillPointTempData.status < 0x40) {
            g_skillPointTempData.takeDowns++;
            if (g_skillPointTempData.takeDowns >= 4) {
                HUD_oneLiner__FPCcUi(0, 0x765);
                GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 7);
                g_skillPointTempData.status = 0x40;
            }
        }
        return &states->recover;
    }
    return self;
}

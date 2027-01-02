/* FinalBossFightController_KlunkDefeated__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the fight: marks Klunk as defeated, queues the final movie, switches off
 * all suits. When the skill point byte is between 1 and 63, also shows a message, sets a
 * global flag and raises the byte to 64.
 */

typedef struct BossParams {
    char pad_00[0x4];
    struct Moby *klunk; /* 0x04 */
    struct Moby *kingpin; /* 0x08 */
    struct Moby *roboRatchet; /* 0x0C */
    struct Moby *nefarious; /* 0x10 */
    struct Moby *arena; /* 0x14 */
} BossParams;

typedef struct SuitStatus {
    int timer; /* 0x00 */
    int state; /* 0x04 */
} SuitStatus;

typedef struct BossState {
    int activatedCount; /* 0x00 */
    int currentSuit; /* 0x04 */
    SuitStatus suits[3]; /* 0x08 */
    char pad_20[0x40];
    unsigned char klunkDefeated; /* 0x60 */
    unsigned char suitDefeated; /* 0x61 */
    unsigned char movieFinished; /* 0x62 */
    unsigned char moviePending; /* 0x63 */
} BossState;

typedef struct Moby {
    char pad_00[0x54];
    BossParams *params; /* 0x54 */
    BossState *state; /* 0x58 */
} Moby;


typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char bossSkillPoint; /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;

extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void KlunkKingpin_SetSuitActive__FP4Mobyb(Moby *suit, int active);
extern void RoboRatchet_SetSuitActive__FP4Mobyb(Moby *suit, int active);
extern void Nefarious_SetSuitActive__FP4Mobyb(Moby *suit, int active);
extern void HUD_oneLiner__FPCcUi(const char *voice, unsigned int textId);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void FinalBossFightController_KlunkDefeated__FP4Moby(Moby *self)
{
    BossState *state = self->state;
    BossParams *params = self->params;

    state->klunkDefeated = 1;
    state->moviePending = 1;
    CONTROLLER_SetActiveContext__FUi(0x200);
    KlunkKingpin_SetSuitActive__FP4Mobyb(params->kingpin, 0);
    RoboRatchet_SetSuitActive__FP4Mobyb(params->roboRatchet, 0);
    Nefarious_SetSuitActive__FP4Mobyb(params->nefarious, 0);
    if (g_skillPointTempData.bossSkillPoint > 0 && g_skillPointTempData.bossSkillPoint < 0x40) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x20, 0xFF, 0);
        g_skillPointTempData.bossSkillPoint = 0x40;
    }
}

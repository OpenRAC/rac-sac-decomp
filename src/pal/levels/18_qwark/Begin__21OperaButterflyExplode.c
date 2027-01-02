/* Begin__21OperaButterflyExplode -- 160 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Bounces the player off the butterfly, reports the kill and counts it for the combo; the
 * fifth in a row earns the skill point.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct PLAYER {
    char pad_000[0xB0];
    float velocityY;                /* 0xB0 */
    char pad_0B4[0x1AC];
    Moby *moby;                     /* 0x260 */
} PLAYER;

/* The holder of the active player. */
typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char unk_0C;           /* 0x0C */
    unsigned char unk_0D;           /* 0x0D */
} SkillPointTempData;

extern PlayerRef g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern int D_L18_002141EC;

extern void OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(Moby *enemy, int type,
                                                                           Moby *source);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void Begin__21OperaButterflyExplode(State *self)
{
    g_pActivePlayer.player->velocityY = -g_pActivePlayer.player->velocityY;
    OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(self->machine->moby, 0,
                                                                   g_pActivePlayer.player->moby);
    D_L18_002141EC++;
    if (D_L18_002141EC >= 5) {
        SkillPointTempData *data = &g_skillPointTempData;

        if (data->unk_0C > 0 && data->unk_0C < 0x40) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1C, 0xFF, 4);
            data->unk_0C = 0x40;
        }
    }
}

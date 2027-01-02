/* func_L11_10B1E0 -- 316 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks whether the player's target point has entered the trigger of a level
 * exit, arms the exit when it has, and in the gondola level opens the pause
 * screen or sets a flag. There the level id is read again and tested against
 * zero, although it is known to be 11.
 */

typedef struct ExitParams {
    char pad_00[0xC];
    const void *trigger;                                  /* 0x0C */
} ExitParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                                   /* 0x45 */
    char pad_46[0xE];
    ExitParams *params;                                   /* 0x54 */
    char pad_58[0x18];
    float delay;                                          /* 0x70 */
} Moby;

typedef struct PlayerControl {
    char pad_00[0x44];
    int mode;                                             /* 0x44 */
} PlayerControl;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;                             /* 0x2A4 */
    char pad_2A8[0x2CC];
    PlayerControl *control;                               /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern void *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern unsigned int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void PAUSEMODE_RequestScreenWithNoPreviousScreenTracking__FUi(unsigned int screen);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, int flagA, int flagB);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

static __inline__ int IsInMode(const PlayerControl *control, int mode)
{
    return control->mode == mode;
}

void func_L11_10B1E0(Moby *self)
{
    ExitParams *params = self->params;

    if (params->trigger != 0 &&
        TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(
            params->trigger, ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex))) {
        self->mode = 1;
        self->delay = 25.0f;
        if (G_levelId == 11) {
            if (!GLOBAL_GetFlag__FUiUc(200, 0xFF) && IsChallengeWon(G_levelId, 2)) {
                if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
                    PAUSEMODE_RequestScreenWithNoPreviousScreenTracking__FUi(14);
                } else {
                    PAUSEMODE_SetPauseMode__FUibT1(14, 0, 1);
                }
            } else {
                GLOBAL_SetFlag__FUiUcUc(200, 1, 0xFF);
            }
        }
    } else if (!IsInMode(g_pActivePlayer->control, 1)) {
        self->mode = 0;
    }
}

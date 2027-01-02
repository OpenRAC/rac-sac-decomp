/* TitaniumBolt_Finish__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the pick-up scene of a titanium bolt: removes the bolt, gives control
 * back to the player, shows the help text, records the bolt and saves.
 */

typedef struct TitaniumBoltParams {
    char pad_00[0x1C];
    unsigned char bolt;         /* 0x1C */
} TitaniumBoltParams;

typedef struct TitaniumBoltState {
    char pad_00[0x38];
    int level;                  /* 0x38 */
} TitaniumBoltState;

typedef struct Moby {
    char pad_00[0x54];
    TitaniumBoltParams *params; /* 0x54 */
    TitaniumBoltState *state;   /* 0x58 */
} Moby;

typedef struct StateMachine {
    void *states[5];
} StateMachine;

typedef struct Player {
    char pad_000[0xAB4];
    StateMachine machine;       /* 0xAB4 */
    char pad_AC8[0x728];
    unsigned int flags;         /* 0x11F0 */
} Player;

extern Player *g_pActivePlayer;
extern int G_levelId;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void LevelMusic_Fade__FUib(unsigned int channel, int stop);
extern void CAMERA_PopSystemUpdate__F14CameraSystemID(int system);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void GLOBALVARS_SetTitaniumBoltAsFound__FUiUi(unsigned int level, unsigned int bolt);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int level, int force);

/* Shows a help text until it is replaced. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

void TitaniumBolt_Finish__FP4Moby(Moby *moby)
{
    TitaniumBoltParams *params = moby->params;
    TitaniumBoltState *state = moby->state;
    Player *player;

    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    player = g_pActivePlayer;
    MOBY_SetEnemyCanUpdate__Fb(1);
    SetActiveState__12StateMachineP5State(&player->machine, 0);
    player->flags |= 2;
    LevelMusic_Fade__FUib(0, 1);
    CAMERA_PopSystemUpdate__F14CameraSystemID(0);
    HUD_oneLiner__FPCcUi(0, 0x75A);
    SHOW_HELP("ht_titanium_bolt", -0xB5);
    GLOBALVARS_SetTitaniumBoltAsFound__FUiUi(state->level, params->bolt);
    MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
}

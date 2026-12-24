/* TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a section of the rhythm game: clears the score, starts the song or
 * the intro, takes control from the player and picks the inputs of the section
 * for the current difficulty.
 */

typedef struct TimedButtonControllerSectionInfo TimedButtonControllerSectionInfo;

/* The inputs of a section for one difficulty. */
typedef struct InputList {
    unsigned char *inputs;      /* 0x00 */
} InputList;

typedef struct SectionInput {
    InputList *lists;           /* 0x00 */
    int beatsPerInput;          /* 0x04 */
} SectionInput;

typedef struct ControllerParams {
    int unk_00;                 /* 0x00 */
    int song;                   /* 0x04 */
    char pad_08[5];
    unsigned char keepPlayerState; /* 0x0D */
} ControllerParams;

typedef struct ControllerState {
    const TimedButtonControllerSectionInfo *info; /* 0x00 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    ControllerParams *params;   /* 0x54 */
    ControllerState *state;     /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
} Moby;

typedef struct StateMachine {
    void *states[5];
} StateMachine;

typedef struct Player {
    char pad_000[0xAB4];
    StateMachine machine;       /* 0xAB4 */
    char pad_AC8[0x1F0];
    char timedButtonState[4];   /* 0xCB8 */
} Player;

typedef struct GameOffset {
    float beats;                /* 0x00 */
} GameOffset;

typedef struct CurrentInput {
    int index;                  /* 0x00 */
} CurrentInput;

typedef struct BeatsPerInput {
    int count;                  /* 0x00 */
} BeatsPerInput;

extern Player *g_pActivePlayer;
extern unsigned int D_L02_00348E58;
extern unsigned int D_L02_00348E5C;
extern int D_L02_00349408;
extern int D_L02_0034940C;
extern int D_L02_00348E48;
extern int D_L02_00348E4C;
extern int D_L02_00348E50;
extern int D_L02_00348E54;
extern CurrentInput D_L02_00348E60;
extern GameOffset D_L02_00348E64;
extern unsigned char D_L02_00348E68[240];
extern const char *D_L02_00212390[];
extern InputList D_L02_00349424;
extern BeatsPerInput D_L02_00349428;

extern int TimedButtonController_GetCurrentSegmentId__Fv(void);
extern void GLOBALVARS_SetTimingSectionSeen__FUcUc(unsigned char section, unsigned char difficulty);
extern void TimedButtonController_ResetPointsHUD__Fv(void);
extern int TimedButtonController_PlaySong__FPCc(const char *name);
extern void TimedButtonController_StartIntro__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int GLOBALVARS_GetSectionTimingDifficulty__FUcUc(unsigned char section, unsigned char difficulty);
extern void TimedButtonController_SetCurrentInputToNextValid__FPC32TimedButtonControllerSectionInfo(const TimedButtonControllerSectionInfo *info);

void TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf(Moby *moby, const TimedButtonControllerSectionInfo *info, const SectionInput *input, unsigned char section, float offset)
{
    ControllerState *state = moby->state;
    ControllerParams *params = moby->params;
    Player *player;
    int i;

    state->info = info;
    if (moby->mode == 0 || moby->mode == 6) {
        GLOBALVARS_SetTimingSectionSeen__FUcUc(TimedButtonController_GetCurrentSegmentId__Fv(), section);
        D_L02_00348E58 = 0;
        D_L02_00348E5C = 0;
        D_L02_00349408 = 0;
        D_L02_0034940C = 0;
        D_L02_00348E48 = 0;
        D_L02_00348E4C = 0;
        D_L02_00348E50 = 0;
        D_L02_00348E54 = 0;
        TimedButtonController_ResetPointsHUD__Fv();
        moby->flags &= ~0x10;
        for (i = 0; i < 240; i++)
            D_L02_00348E68[i] = 0;
        D_L02_00348E64.beats += offset;
        if (params->song >= 0) {
            if (!TimedButtonController_PlaySong__FPCc(D_L02_00212390[params->song]))
                return;
            moby->mode = 1;
        } else {
            TimedButtonController_StartIntro__FP4Moby(moby);
        }
        player = g_pActivePlayer;
        if (!params->keepPlayerState)
            SetActiveState__12StateMachineP5State(&player->machine, player->timedButtonState);
        CONTROLLER_SetActiveContext__FUi(0x80);
        D_L02_00349424 = input->lists[GLOBALVARS_GetSectionTimingDifficulty__FUcUc(TimedButtonController_GetCurrentSegmentId__Fv(), section)];
        D_L02_00349428.count = input->beatsPerInput;
        D_L02_00348E60.index = -1;
        TimedButtonController_SetCurrentInputToNextValid__FPC32TimedButtonControllerSectionInfo(state->info);
    }
}

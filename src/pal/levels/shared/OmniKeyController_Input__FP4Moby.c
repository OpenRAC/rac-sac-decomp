/* OmniKeyController_Input__FP4Moby -- 584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the pad for the tile minigame: the quit confirmation, leaving after the
 * game is over, the fast and fire buttons, and moving the prongs left or right
 * with key repeat.
 */

/* One layer of a tile. */
typedef struct {
    unsigned int texture;           /* 0x00 */
    float x;                        /* 0x04 */
    float y;                        /* 0x08 */
    char pad_0C;
    unsigned char special;          /* 0x0D */
    char pad_0E[6];
    unsigned char visible;          /* 0x14 */
    char pad_15[3];
} OmniKeyTile;

typedef struct {
    OmniKeyTile front;              /* 0x00 */
    OmniKeyTile cover;              /* 0x18 */
    int phase;                      /* 0x30 */
    int unk_34;
    int column;                     /* 0x38 */
    int unk_3C;
    char pad_40[8];
    unsigned char covered;          /* 0x48 */
    char pad_49[3];
} TileSlot;

typedef struct {
    int column;                     /* 0x000 */
    unsigned char fast;             /* 0x004 */
    unsigned char fire;             /* 0x005 */
    char pad_006[2];
    TileSlot slots[9];              /* 0x008 */
    int deployTimer;                /* 0x2B4 */
    char pad_2B8[0x82C];
    float deployDelay;              /* 0xAE4 */
    int repeatTimer;                /* 0xAE8 */
    char pad_AEC[4];
    int introTimer;                 /* 0xAF0 */
    unsigned char dropSpecial;      /* 0xAF4 */
    unsigned char confirmQuit;      /* 0xAF5 */
} ControllerState;

typedef struct {
    int columns;                    /* 0x00 */
    int prongs;                     /* 0x04 */
} ControllerParams;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    ControllerParams *params;       /* 0x54 */
    ControllerState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct { float x, y, z; } VEC3;
typedef struct { unsigned int word_00, word_04; } SoundHandle;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int pad);
extern int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int pad);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int OmniKeyController_IsGameOver__FP4Moby(Moby *self);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void SOUND_PauseAll__Fb(int pause);
extern void LevelMusic_SetAmbientScale__Ff(float scale);
extern const SoundHandle D_L04_003D1490;

static __inline__ void ResumeGame(void)
{
    CONTROLLER_SetActiveContext__FUi(2);
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    SOUND_PauseAll__Fb(0);
    LevelMusic_SetAmbientScale__Ff(1.0f);
}

void OmniKeyController_Input__FP4Moby(Moby *self)
{
    ControllerState *state = self->state;
    ControllerParams *params = self->params;

    if (state->confirmQuit) {
        if (CONTROLLER_GetButtonsPressed__FUi(0x80) & 0x40) {
            state->confirmQuit = 0;
        } else if (CONTROLLER_GetButtonsPressed__FUi(0x80) & 0x400) {
            state->confirmQuit = 0;
        } else if (CONTROLLER_GetButtonsPressed__FUi(0x80) & 0x10) {
            self->mode = 3;
            ResumeGame();
        }
        return;
    }
    if (OmniKeyController_IsGameOver__FP4Moby(self)) {
        if (CONTROLLER_GetButtonsPressed__FUi(0x80) & 0x80) {
            if (self->phase == 3) {
                self->mode = 2;
                self->flags |= 0x10;
            } else {
                self->mode = 3;
            }
            ResumeGame();
        }
        return;
    }
    if (CONTROLLER_GetButtonsPressed__FUi(0x80) & 0x400) {
        state->confirmQuit = 1;
        return;
    }
    if (state->introTimer >= 10) {
        state->fast = (CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x80) >> 3) & 1;
    } else {
        state->fast = 0;
    }
    state->fire = ((int)CONTROLLER_GetButtonsPressed__FUi(0x80) >> 7) & 1;
    if (CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x80) & 1) {
        if (state->repeatTimer++ % 6 == 0) {
            if (state->column > -params->prongs + 1) {
                state->column--;
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D1490, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }
        }
    } else if (CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x80) & 2) {
        if (state->repeatTimer++ % 6 == 0) {
            if (state->column < params->columns - 1) {
                state->column++;
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D1490, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }
        }
    } else {
        state->repeatTimer = 0;
    }
}

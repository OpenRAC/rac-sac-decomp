/* HighStakesGBController_Init__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that the arena, its six entrances and its wave object are all linked,
 * then resets the controller and publishes it.
 * The phase is cleared and then set to 0xFF, as in the original code.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                    /* 0x260 */
} PLAYER;

typedef struct ControllerParams {
    Moby *arenas[8];               /* 0x00 */
    Moby *triggers[8];             /* 0x20 */
    Moby *entrances[6];            /* 0x40 */
    Moby *wave;                    /* 0x58 */
} ControllerParams;

typedef struct ControllerState {
    char pad_00[0xC];
    void (*onExit)(void);          /* 0x0C */
    Moby *playerMoby;              /* 0x10 */
} ControllerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;            /* 0x45 */
    unsigned char phase;           /* 0x46 */
    char pad_47[0xD];
    ControllerParams *params;      /* 0x54 */
    ControllerState *state;        /* 0x58 */
};

typedef struct PlayerRef {
    PLAYER *p;
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern Moby *D_L15_0025986C;

int HighStakesGBController_Init__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;
    int i;

    self->mode = 0;
    if (params->arenas[0] == 0) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        if (params->entrances[i] == 0) {
            return 0;
        }
    }
    if (params->wave == 0) {
        return 0;
    }
    state->onExit = 0;
    self->phase = 0;
    state->playerMoby = g_pActivePlayer.p->moby;
    self->phase = 0xFF;
    D_L15_0025986C = self;
    return 1;
}

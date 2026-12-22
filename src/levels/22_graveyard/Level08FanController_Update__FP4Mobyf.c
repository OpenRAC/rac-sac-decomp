/* Level08FanController_Update__FP4Mobyf -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the fans of level 8. Once the first fan's switch is thrown, the player loses
 * control, a cut scene starts and the fans start one after the other. The player
 * gets control back when the cut scene is over.
 */

typedef struct Moby Moby;

typedef struct FanControllerParams {
    Moby *trigger;                  /* 0x00 */
    Moby *fans[5];                  /* 0x04 */
    Moby *camera;                   /* 0x18 */
} FanControllerParams;

typedef struct FanControllerState {
    unsigned int fan;               /* 0x00 */
    unsigned char inCutScene;       /* 0x04 */
} FanControllerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    FanControllerParams *params;    /* 0x54 */
    FanControllerState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
};

typedef struct PLAYER PLAYER;

typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CutCam2_Activate__FP4Moby(Moby *camera);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern unsigned char MOBY_GetEnemyCanUpdate__Fv(void);
extern void Level08Fan_Start__FP4Moby(Moby *fan);

void Level08FanController_Update__FP4Mobyf(Moby *self, float dt)
{
    FanControllerParams *params = self->params;
    FanControllerState *state = self->state;

    switch (self->phase) {
    case 0:
        if (params->trigger->mode == 2) {
            self->timer = 0.3f;
            self->phase = 1;
            if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer.player))
                FIRSTPERSON_ExitState__FP6PLAYERb(g_pActivePlayer.player, 0);
            CONTROLLER_SetActiveContext__FUi(0x200);
            state->inCutScene = 1;
            CutCam2_Activate__FP4Moby(params->camera);
            MOBY_SetEnemyCanUpdate__Fb(0);
        }
        break;
    case 1:
        self->timer = self->timer + dt;
        if (self->timer >= 0.3f) {
            Level08Fan_Start__FP4Moby(params->fans[state->fan]);
            self->timer = 0.0f;
            state->fan++;
            if (state->fan >= 5)
                self->phase = 2;
        }
        break;
    case 2:
        /* All the fans run. */
        break;
    }
    if (state->inCutScene) {
        if (!MOBY_GetEnemyCanUpdate__Fv() && params->camera->mode == 3) {
            MOBY_SetEnemyCanUpdate__Fb(1);
            self->mode = 2;
        }
        if (params->camera->flags & 6) {
            CONTROLLER_SetActiveContext__FUi(2);
            state->inCutScene = 0;
        }
    }
}

/* DamController_UpdateCrackScene__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the scene of the first crack: the water of the leak starts after a
 * moment, then the enemies, the camera and the controls go back to the game.
 */

struct Moby;

typedef struct DamControllerState {
    char pad_00[0x6C];
    struct Moby *leak;              /* 0x6C */
} DamControllerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    DamControllerState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern void DamLeak_PauseWater__FP4Mobyb(Moby *self, int pause);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void DamSponge_PauseAll__FbP4Moby(int pause, Moby *except);
extern unsigned char D_L27_0020B734;
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void DamController_UpdateCrackScene__FP4Moby(Moby *self)
{
    DamControllerState *state = self->state;

    if (self->phase == 0) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.75f) {
            self->timer = 0.0f;
            DamLeak_PauseWater__FP4Mobyb(state->leak, 0);
            self->phase = 1;
        }
    } else {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 2.0f) {
            MOBY_SetEnemyCanUpdate__Fb(1);
            DamSponge_PauseAll__FbP4Moby(0, 0);
            D_L27_0020B734 = 1;
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            CONTROLLER_SetActiveContext__FUi(2);
            self->mode = 0;
        }
    }
}

/* OperaClam_SpawnInWave__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the clam with its wave. A clam that got no place at its controller is
 * destroyed; the others take a value from their linked moby and the draw flags of
 * the current verse.
 */

typedef struct Moby Moby;

typedef struct ClamContent {
    char pad_00[0x30];
    unsigned int controllerIndex;            /* 0x30 */
    int unk_34;                     /* 0x34 */
} ClamContent;

typedef struct ClamParams {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} ClamParams;

typedef struct ControllerState {
    char pad_000[0x18C];
    int unk_18C;                    /* 0x18C */
} ControllerState;

struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
};

extern void OperaShared_SpawnInWave__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int OperaController_GetCurrentVerse__Fv(void);

void OperaClam_SpawnInWave__FP4Moby(Moby *self)
{
    ClamContent *state = self->state;
    ClamParams *params = self->params;

    OperaShared_SpawnInWave__FP4Moby(self);
    if (state->controllerIndex == 0xFF) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    state->unk_34 = ((ControllerState *)params->controller->state)->unk_18C;
    if (OperaController_GetCurrentVerse__Fv() == 4) {
        self->drawFlags = 0xFFFC;
    } else {
        self->drawFlags = 0xFFFA;
    }
}

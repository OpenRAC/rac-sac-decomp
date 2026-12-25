/* OperaAlienSmall_SpawnInWave__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a small opera alien, takes over a value of its controller and picks the
 * draw flags that suit the current verse.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct ControllerState {
    char pad_000[0x18C];
    int unk_18C;                    /* 0x18C */
} ControllerState;

typedef struct OperaAlienSmallParams {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} OperaAlienSmallParams;

typedef struct OperaAlienSmallContent {
    char pad_00[0x34];
    int unk_34;                     /* 0x34 */
} OperaAlienSmallContent;

extern void OperaShared_SpawnInWave__FP4Moby(Moby *self);
extern int OperaController_GetCurrentVerse__Fv(void);

void OperaAlienSmall_SpawnInWave__FP4Moby(Moby *self)
{
    OperaAlienSmallParams *params = self->params;
    OperaAlienSmallContent *content = self->state;

    OperaShared_SpawnInWave__FP4Moby(self);
    content->unk_34 = ((ControllerState *)params->controller->state)->unk_18C;
    if (OperaController_GetCurrentVerse__Fv() == 4)
        self->drawFlags = 2;
    else
        self->drawFlags = 4;
}

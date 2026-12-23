/* GasTrapController_Init__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that a gas trap controller has its volumes, a gas trap and a shrub,
 * then clears its timers and sounds. Returns 0 when a link is missing.
 */

typedef struct Moby Moby;

typedef struct GasTrapControllerParams {
    Moby *volumes[2];  /* 0x00 */
    Moby *traps[8];    /* 0x08 */
    void *shrubA;      /* 0x28 */
    void *shrubB;      /* 0x2C */
} GasTrapControllerParams;

typedef struct GasTrapControllerState {
    float field_00;          /* 0x00 */
    float field_04;          /* 0x04 */
    float field_08;          /* 0x08 */
    float field_0C;          /* 0x0C */
    unsigned char field_10;  /* 0x10 */
    int soundA;              /* 0x14 */
    int soundB;              /* 0x18 */
} GasTrapControllerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;               /* 0x45 */
    char pad_46[0x0E];
    GasTrapControllerParams *params;  /* 0x54 */
    GasTrapControllerState *state;    /* 0x58 */
    char pad_5C[0x1A];
    unsigned char drawDistance;       /* 0x76 */
};

typedef struct SoundHandle {
    int value;
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;

int GasTrapController_Init__FP4Moby(Moby *self)
{
    GasTrapControllerParams *params = self->params;
    GasTrapControllerState *state = self->state;

    if (self->mode == 0 || params->traps[0] == 0) {
        return 0;
    }
    if (params->shrubA == 0) {
        return 0;
    }

    state->field_00 = state->field_04 = state->field_08 = state->field_0C = 0.0f;
    self->mode = 0;
    state->field_10 = 0;
    state->soundA = G_invalidSoundHandle.value;
    state->soundB = G_invalidSoundHandle.value;
    self->drawDistance = 30;
    return 1;
}

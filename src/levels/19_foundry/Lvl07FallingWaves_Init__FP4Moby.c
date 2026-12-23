/* Lvl07FallingWaves_Init__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the falling waves placed in the object's parameters and picks its
 * starting mode; a wave set whose checkpoint has been passed starts finished.
 */

typedef struct Moby Moby;

typedef struct WavesParams {
    Moby *waves[17];    /* 0x00, ends with a null entry */
    int autoStart;      /* 0x44 */
    int checkpoint;     /* 0x48, negative when unused */
} WavesParams;

typedef struct WavesState {
    int current;        /* 0x00 */
    int waveCount;      /* 0x04 */
    int unk_08;         /* 0x08 */
} WavesState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    char pad_46[0xE];
    WavesParams *params;    /* 0x54 */
    WavesState *state;      /* 0x58 */
};

typedef struct GlobalVars {
    char pad_0000[0xF754];
    unsigned char checkpoint;       /* 0xF754 */
    unsigned char checkpointValid;  /* 0xF755 */
} GlobalVars;

extern GlobalVars *pGV;

int Lvl07FallingWaves_Init__FP4Moby(Moby *self)
{
    WavesParams *params = self->params;
    WavesState *state = self->state;

    if (pGV->checkpointValid && params->checkpoint >= 0 && pGV->checkpoint >= params->checkpoint) {
        self->mode = 3;
        return 1;
    }

    state->waveCount = 0;
    while (params->waves[state->waveCount] != 0) {
        state->waveCount++;
    }
    state->unk_08 = 0;
    state->current = 0;
    if (params->autoStart) {
        self->mode = 1;
    } else {
        self->mode = 2;
    }
    return 1;
}

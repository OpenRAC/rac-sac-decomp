/* OmniKeyController_UpdateGameSpeed__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the controller timer: after the start delay, ramps the three game
 * speeds from their first to their last value, then holds the last values.
 */

typedef struct OmniKeyParams {
    char pad_00[8];
    float deploySpeedStart;     /* 0x08 */
    float deploySpeedEnd;       /* 0x0C */
    float tileSpeedStart;       /* 0x10 */
    float tileSpeedEnd;         /* 0x14 */
    float prongSpeedStart;      /* 0x18 */
    float prongSpeedEnd;        /* 0x1C */
    float startDelay;           /* 0x20 */
    float rampTime;             /* 0x24 */
} OmniKeyParams;

typedef struct OmniKeyState {
    char pad_000[0xADC];
    float deploySpeed;          /* 0xADC */
    float tileSpeed;            /* 0xAE0 */
    float prongSpeed;           /* 0xAE4 */
} OmniKeyState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    OmniKeyParams *params;      /* 0x54 */
    OmniKeyState *state;        /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

static __inline__ float Lerp(float from, float to, float t)
{
    return from + (to - from) * t;
}

void OmniKeyController_UpdateGameSpeed__FP4Moby(Moby *self)
{
    OmniKeyParams *params = self->params;
    OmniKeyState *state = self->state;

    if (self->phase == 0) {
        self->timer += 1.0f;
        if (self->timer >= params->startDelay) {
            self->timer = 0.0f;
            self->phase = 1;
        }
    } else if (self->phase == 1) {
        float t;

        self->timer += 1.0f;
        t = self->timer / params->rampTime;
        if (t >= 1.0f) {
            self->phase = 2;
            state->deploySpeed = params->deploySpeedEnd;
            state->tileSpeed = params->tileSpeedEnd;
            state->prongSpeed = params->prongSpeedEnd;
        } else {
            state->deploySpeed = Lerp(params->deploySpeedStart, params->deploySpeedEnd, t);
            state->tileSpeed = Lerp(params->tileSpeedStart, params->tileSpeedEnd, t);
            state->prongSpeed = Lerp(params->prongSpeedStart, params->prongSpeedEnd, t);
        }
    }
}

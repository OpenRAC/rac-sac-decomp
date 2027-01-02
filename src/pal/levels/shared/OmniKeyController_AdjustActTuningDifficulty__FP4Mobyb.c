/* OmniKeyController_AdjustActTuningDifficulty__FP4Mobyb -- 132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the controller's timer five seconds forward to make the game harder, up to
 * the end of the running phase, or back to make it easier, down to zero.
 */

typedef struct OmniKeyParams {
    int nStacks;                /* 0x00 */
    int nProngs;                /* 0x04 */
    float fallSpeedStart;       /* 0x08 */
    float fallSpeedEnd;         /* 0x0C */
    float prongSpeedStart;      /* 0x10 */
    float prongSpeedEnd;        /* 0x14 */
    float deployDelayStart;     /* 0x18 */
    float deployDelayEnd;       /* 0x1C */
    float startDelay;           /* 0x20 */
    float rampTime;             /* 0x24 */
} OmniKeyParams;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    OmniKeyParams *params;      /* 0x54 */
    char pad_58[0x18];
    float timer;                /* 0x70 */
} Moby;

void OmniKeyController_AdjustActTuningDifficulty__FP4Mobyb(Moby *self, int harder)
{
    OmniKeyParams *params = self->params;

    if (harder) {
        self->timer += 125.0f;
        if (self->phase == 0) {
            if (self->timer > params->startDelay)
                self->timer = params->startDelay;
        } else if (self->phase == 1) {
            if (self->timer > params->rampTime)
                self->timer = params->rampTime;
        }
    } else {
        self->timer -= 125.0f;
        if (self->timer < 0.0f)
            self->timer = 0.0f;
    }
}

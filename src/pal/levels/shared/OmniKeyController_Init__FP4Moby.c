/* OmniKeyController_Init__FP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the controller's tuning from seconds into frames: speeds are divided by the
 * twenty-five frames of a second, times are multiplied and cut to whole frames.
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
    char pad_00[0x54];
    OmniKeyParams *params;      /* 0x54 */
} Moby;

int OmniKeyController_Init__FP4Moby(Moby *self)
{
    OmniKeyParams *params = self->params;

    params->fallSpeedStart *= 1.0f / 25.0f;
    params->fallSpeedEnd *= 1.0f / 25.0f;
    params->prongSpeedStart *= 1.0f / 25.0f;
    params->prongSpeedEnd *= 1.0f / 25.0f;
    params->deployDelayStart = (int)(params->deployDelayStart * 25.0f);
    params->deployDelayEnd = (int)(params->deployDelayEnd * 25.0f);
    params->startDelay = (int)(params->startDelay * 25.0f);
    params->rampTime = (int)(params->rampTime * 25.0f);
    return 1;
}

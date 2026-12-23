/* BioSuspensionController_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the timer when the controller is a timed one and resolves its trigger;
 * returns 0 when the trigger is missing.
 */

struct Trigger;

typedef struct TriggerLink {
    struct Trigger *trigger;        /* 0x00 */
} TriggerLink;

typedef struct SuspensionParams {
    unsigned char timed;            /* 0x00 */
    unsigned char emitParticles;    /* 0x01 */
    char pad_02[2];
    float period;                   /* 0x04 */
    TriggerLink area;               /* 0x08 */
} SuspensionParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SuspensionParams *params;       /* 0x54 */
    char pad_58[0x18];
    float timer;                    /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

int BioSuspensionController_Init__FP4Moby(Moby *self)
{
    SuspensionParams *params = self->params;

    if (params->timed)
        self->timer = params->period;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->area))
        return 0;
    self->drawDistance = 40;
    self->updateDistance = 40;
    return 1;
}

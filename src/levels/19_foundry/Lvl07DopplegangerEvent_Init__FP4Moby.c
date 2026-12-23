/* Lvl07DopplegangerEvent_Init__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Accepts the event only if all its links are set; clears its done flag on the
 * first initialisation.
 */

typedef struct EventParams {
    void *startTrigger;                     /* 0x00 */
    void *watchTrigger;                     /* 0x04 */
    void *doppleganger;                     /* 0x08 */
    void *camera;                           /* 0x0C */
} EventParams;

typedef struct EventState {
    unsigned char done;                     /* 0x00 */
} EventState;

typedef struct Moby {
    char pad_00[0x54];
    EventParams *params;                    /* 0x54 */
    EventState *state;                      /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;

int Lvl07DopplegangerEvent_Init__FP4Moby(Moby *self)
{
    EventParams *params = self->params;
    EventState *state = self->state;

    if (params->startTrigger == 0 || params->watchTrigger == 0 || params->doppleganger == 0
        || params->camera == 0) {
        return 0;
    }
    if (g_moby_firstInit) {
        state->done = 0;
    }
    return 1;
}

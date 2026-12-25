/* EndMovie_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the two triggers of the end movie object and opens its movie the first time.
 * The result of linking the second trigger is not used.
 */

typedef struct TriggerLink {
    const void *trigger;                    /* 0x00 */
    char pad_04[8];
} TriggerLink;

typedef struct EndMovieParams {
    TriggerLink start;                      /* 0x00 */
    TriggerLink second;                     /* 0x0C */
} EndMovieParams;

typedef struct EndMovieState {
    unsigned int movie;                     /* 0x00 */
} EndMovieState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    EndMovieParams *params;                 /* 0x54 */
    EndMovieState *state;                   /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int VID_OpenMovie__FUi(unsigned int movie);

int EndMovie_Init__FP4Moby(Moby *self)
{
    EndMovieParams *params = self->params;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->start)) {
        return 0;
    }
    self->phase = 0;
    MOBY_InitTriggerLink__FP11TriggerLink(&params->second);
    if (g_moby_firstInit) {
        EndMovieState *state = self->state;

        state->movie = VID_OpenMovie__FUi(self->mode);
    }
    return 1;
}

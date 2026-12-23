/* CLANKSTEALTH_SegmentController_Init__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a stealth segment: prepares its two trigger lists and, on the first
 * init of the level, clears the flags of its enemies.
 */

typedef struct TriggerLink {
    int trigger;                            /* 0x00 */
} TriggerLink;

typedef struct SegmentParams {
    char pad_00[0x40];
    TriggerLink startLinks[0x10];           /* 0x40 */
    TriggerLink endLinks[0x10];             /* 0x80 */
} SegmentParams;

typedef struct SegmentState {
    char pad_00[0x64];
    int unk_64;                             /* 0x64 */
    unsigned char unk_68[0x18];             /* 0x68 */
} SegmentState;

typedef struct Moby {
    char pad_00[0x54];
    SegmentParams *params;                  /* 0x54 */
    SegmentState *state;                    /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern void GU_SetupTriggerLinkArray__FP11TriggerLinkUi(TriggerLink *links, unsigned int count);

int CLANKSTEALTH_SegmentController_Init__FP4Moby(Moby *moby)
{
    SegmentParams *params = moby->params;
    SegmentState *state = moby->state;
    unsigned int i;

    GU_SetupTriggerLinkArray__FP11TriggerLinkUi(params->startLinks, 0x10);
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi(params->endLinks, 0x10);
    state->unk_64 = -1;
    if (g_moby_firstInit) {
        for (i = 0; i < 0x18; i++) {
            state->unk_68[i] = 0;
        }
    }
    return 1;
}

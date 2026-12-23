/* HoloMonocle_ResetDetailTextBox__FP4Mobyb -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rewinds the monocle's detail text box; a full reset also forgets the text it shows.
 */

typedef struct HoloMonocleState {
    char pad_00[0x84];
    int detailIndex;                /* 0x84 */
    int field_88;                   /* 0x88 */
    int field_8C;                   /* 0x8C */
    int field_90;                   /* 0x90 */
    int field_94;                   /* 0x94 */
    int field_98;                   /* 0x98 */
    int field_9C;                   /* 0x9C */
} HoloMonocleState;

typedef struct Moby {
    char pad_00[0x58];
    HoloMonocleState *state;        /* 0x58 */
} Moby;

typedef struct tFontPrintWindowData {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int height;                     /* 0x0C */
} tFontPrintWindowData;

extern tFontPrintWindowData D_L01_003B1D60;
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);

void HoloMonocle_ResetDetailTextBox__FP4Mobyb(Moby *self, int full)
{
    HoloMonocleState *state = self->state;

    if (full) {
        state->detailIndex = -1;
        state->field_88 = 0;
        state->field_8C = 0;
        state->field_9C = 0;
    }
    state->field_90 = 0;
    state->field_98 = 0;
    state->field_94 = 0;
    HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003B1D60);
}

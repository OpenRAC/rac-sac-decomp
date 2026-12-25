/* TimedButtonController_BlockPreSequence__FP4Mobyb -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the block on the pre-sequence, only while the controller is in
 * mode 3.
 */

typedef struct TimedButtonData {
    char pad_00[0x1C];
    unsigned char blocked;                  /* 0x1C */
} TimedButtonData;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    TimedButtonData *data;                  /* 0x58 */
} Moby;

void TimedButtonController_BlockPreSequence__FP4Mobyb(Moby *moby, int blocked)
{
    TimedButtonData *data = moby->data;

    if (moby->mode == 3) {
        data->blocked = blocked;
    }
}

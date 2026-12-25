/* OmniKeyController_TileLanded__FP4MobyUiUib -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the tiles that landed with and without a match. Six matches make the game
 * harder, six misses easier; nothing is counted while the last kind is the special one.
 * The parameter stack is ignored.
 */

typedef struct OmniKeyData {
    char pad_000[0xAFC];
    int lastKind;               /* 0xAFC */
    int numMatched;             /* 0xB00 */
    int numMissed;              /* 0xB04 */
} OmniKeyData;

typedef struct Moby {
    char pad_00[0x58];
    OmniKeyData *data;          /* 0x58 */
} Moby;

extern void OmniKeyController_AdjustActTuningDifficulty__FP4Mobyb(Moby *self, int harder);

void OmniKeyController_TileLanded__FP4MobyUiUib(Moby *self, unsigned int stack, unsigned int tile, int matched)
{
    OmniKeyData *data = self->data;

    if (matched) {
        if (data->lastKind != 181) {
            data->numMatched++;
            if ((float)data->numMatched >= 6.0f) {
                data->numMatched = 0;
                OmniKeyController_AdjustActTuningDifficulty__FP4Mobyb(self, 1);
            }
        }
    } else if (tile != 0) {
        if (data->lastKind != 181) {
            data->numMatched = 0;
            data->numMissed++;
            if ((float)data->numMissed >= 6.0f) {
                data->numMissed = 0;
                OmniKeyController_AdjustActTuningDifficulty__FP4Mobyb(self, 0);
            }
        }
    }
}

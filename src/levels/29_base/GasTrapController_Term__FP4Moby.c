/* GasTrapController_Term__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the two positional sounds held by the gas trap controller, skipping
 * any handle that is still the invalid sound handle.
 */

struct Moby;

struct GasTrapSoundData {
    unsigned char pad_00[0x14];
    unsigned int soundHandle0;                                     /* 0x14 */
    unsigned int soundHandle1;                                     /* 0x18 */
};

struct GasTrapMoby {
    unsigned char pad_00[0x58];
    struct GasTrapSoundData *data;                        /* 0x58 */
};

extern unsigned int G_invalidSoundHandle;
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int fade);

void GasTrapController_Term__FP4Moby(struct Moby *moby)
{
    struct GasTrapMoby *self = (struct GasTrapMoby *)moby;
    struct GasTrapSoundData *data = self->data;

    if (data->soundHandle0 != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(data->soundHandle0, 1);
    }
    if (data->soundHandle1 != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(data->soundHandle1, 1);
    }
}

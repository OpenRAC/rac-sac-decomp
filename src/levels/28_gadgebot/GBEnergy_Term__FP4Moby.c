/* GBEnergy_Term__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the object's three looping sounds: each handle that is still
 * valid is stopped and then reset to the invalid handle value.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_1C78B8.c.
 */
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern unsigned int G_invalidSoundHandle;

struct GBEnergyData {
    unsigned char reserved_0[0x24C];
    unsigned int handles[3]; /* 0x24C */
};

struct GBEnergyMoby {
    unsigned char reserved_0[0x58];
    struct GBEnergyData *data; /* 0x58 */
};

void GBEnergy_Term__FP4Moby(struct GBEnergyMoby *object)
{
    unsigned int *handle;
    unsigned int i;

    i = 0;
    handle = object->data->handles;
    do {
        i++;
        if (SOUND_IsHandleValid__FUi(*handle) != 0) {
            SOUND_StopPositionalSound__FUib(*handle, 1);
            *handle = G_invalidSoundHandle;
        }
        handle++;
    } while (i < 3);
}

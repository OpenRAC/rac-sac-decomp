/* ZillaBotWave_Term__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/ZillaBotMissile_Term__FP4Moby.c.
 *
 * Stops the positional sound of the wave when its sound handle is still valid.
 */

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

struct ZillaBotWave_58 {
    unsigned char pad_00[0x18];
    unsigned int sound_handle;      /* 0x18 */
};

struct ZillaBotWave {
    unsigned char pad_00[0x58];
    struct ZillaBotWave_58 *field_58;   /* 0x58 */
};

void ZillaBotWave_Term__FP4Moby(struct ZillaBotWave *object)
{
    struct ZillaBotWave_58 *object_1;

    object_1 = object->field_58;
    if (SOUND_IsHandleValid__FUi(object_1->sound_handle) != 0) {
        SOUND_StopPositionalSound__FUib(object_1->sound_handle, 0);
    }
}

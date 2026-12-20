/* OperaLaserQwark_Term__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the laser's looping sound: when its sound handle is still valid,
 * stops the positional sound and resets the handle to the invalid value.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/ZillaBotMissile_Term__FP4Moby.c.
 */
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int G_invalidSoundHandle;

struct Laser_58 {
    unsigned char reserved_0[0x150];
    int sound_handle;      /* 0x150 */
};

struct Laser {
    unsigned char reserved_0[0x58];
    struct Laser_58 *field_58;
};

void OperaLaserQwark_Term__FP4Moby(struct Laser *object)
{
    struct Laser_58 *object_1;

    object_1 = object->field_58;
    if (SOUND_IsHandleValid__FUi(object_1->sound_handle) != 0) {
        SOUND_StopPositionalSound__FUib(object_1->sound_handle, 1);
        object_1->sound_handle = G_invalidSoundHandle;
    }
}

/* DamPlane_Term__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/ZillaBotMissile_Term__FP4Moby.c.
 *
 * Stops the positional sound of the plane when its sound handle is still valid.
 */

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

struct DamPlane_58 {
    unsigned char pad_00[0x4];
    unsigned int sound_handle;      /* 0x04 */
};

struct DamPlane {
    unsigned char pad_00[0x58];
    struct DamPlane_58 *field_58;   /* 0x58 */
};

void DamPlane_Term__FP4Moby(struct DamPlane *object)
{
    struct DamPlane_58 *object_1;

    object_1 = object->field_58;
    if (SOUND_IsHandleValid__FUi(object_1->sound_handle) != 0) {
        SOUND_StopPositionalSound__FUib(object_1->sound_handle, 1);
    }
}

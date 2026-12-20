/* NefariousBomb_Update__FP4Mobyf -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Dispatches the bomb's update to its current phase handler (launching,
 * charging or detonating) based on the state byte.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_13E7A8.c.
 */

struct Moby {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

extern void NefariousBomb_Launching__FP4Moby(struct Moby *object);
extern void NefariousBomb_Charging__FP4Moby(struct Moby *object);
extern void NefariousBomb_Detonating__FP4Moby(struct Moby *object);

void NefariousBomb_Update__FP4Mobyf(struct Moby *object)
{
    switch (object->field_45) {
    case 1:
        NefariousBomb_Launching__FP4Moby(object);
        break;
    case 2:
        NefariousBomb_Charging__FP4Moby(object);
        break;
    case 3:
        NefariousBomb_Detonating__FP4Moby(object);
        break;
    }
}

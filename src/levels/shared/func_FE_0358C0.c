/* func_FE_0358C0 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B9CC8.c (commit 3470a58cb).
 */

extern unsigned int PAUSEMENU_IndividualItemHeight__FP10tPAUSEMENU(unsigned int *object);

void func_FE_0358C0(unsigned int *object) {
    object[0x74 / 4] = object[0x54 / 4] - object[0x50 / 4];
    object[0x74 / 4] /= PAUSEMENU_IndividualItemHeight__FP10tPAUSEMENU(object);
}

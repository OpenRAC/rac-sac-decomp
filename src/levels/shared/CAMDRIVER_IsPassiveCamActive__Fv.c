/* CAMDRIVER_IsPassiveCamActive__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the passive camera flag bits are in the active state.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_003598.c.
 */

extern unsigned long long D_L01_002D5BE0;

int CAMDRIVER_IsPassiveCamActive__Fv(void)
{
    unsigned long long bits = D_L01_002D5BE0;
    unsigned char high = (unsigned char)(bits >> 6);
    int result = 0;

    if ((high & 1) == 0) {
        unsigned char low = (unsigned char)(bits >> 3);
        result = (low & 1) ^ 1;
    }
    return result;
}

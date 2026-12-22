/* DYNAGRID_Enabled__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the dynamic world grid is ready: the grid's state must
 * be valid and its initialization flag must still be clear.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_06_0133A8.c.
 */
typedef struct {
    unsigned char initialized;
    unsigned char valid;
} State;

extern State D_L01_0031A7A8;

int DYNAGRID_Enabled__Fv(void)
{
    struct { unsigned char ready; } result;

    result.ready = 0;
    if (D_L01_0031A7A8.valid)
        result.ready = D_L01_0031A7A8.initialized == 0;
    return result.ready;
}

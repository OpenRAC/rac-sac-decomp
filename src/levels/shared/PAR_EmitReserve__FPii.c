/* PAR_EmitReserve__FPii -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a particle reserve request to the emitter helper with the
 * selected system material entry.
 *
 * Returns the first reserved particle.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/03_kalidon/ENGINE/par/LEVEL_03_097480.c.
 */

extern char D_L01_0032240C[];
extern void *func_L01_060158(int *, void *, void *);

void *PAR_EmitReserve__FPii(int *value, int index)
{
    char *entry = D_L01_0032240C + index * 0x2C;
    return func_L01_060158(value, entry + 0x14, entry);
}

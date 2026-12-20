/* PAR_Emit__FPiii -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the particle emitter table entry for the given index and forwards
 * it, with the record and extra argument, to the emitter routine.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/ENGINE/par/PAR_Emit__FPiii_LEVEL_01.c.
 */

extern char D_L01_0032240C[];
extern void *func_L01_05FF50(int *, void *, void *, int);

void *PAR_Emit__FPiii(int *record, int index, int extra)
{
    char *entry = D_L01_0032240C + index * 44;
    return func_L01_05FF50(record, entry + 20, entry, extra);
}

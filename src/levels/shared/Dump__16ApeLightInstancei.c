/* Dump__16ApeLightInstancei -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the class name of the light instance to the log, then dumps the common
 * instance data.
 */

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeInstancei(void *self, int depth);
extern const char D_FE_00134E60[];

void Dump__16ApeLightInstancei(void *self, int depth)
{
    Printf__6ApeLogPCce(D_FE_00134E60);
    Dump__11ApeInstancei(self, depth);
}

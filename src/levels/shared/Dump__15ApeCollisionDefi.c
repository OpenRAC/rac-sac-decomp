/* Dump__15ApeCollisionDefi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a collision definition to the log.
 */

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeIDefBasei(const void *self, int level);
extern const char D_FE_00134A68[];
extern const char D_FE_001347D0[];

void Dump__15ApeCollisionDefi(const void *self, int level)
{
    Printf__6ApeLogPCce(D_FE_00134A68);
    Dump__11ApeIDefBasei(self, level);
    Printf_NoIndent__6ApeLogPCce(D_FE_001347D0);
}

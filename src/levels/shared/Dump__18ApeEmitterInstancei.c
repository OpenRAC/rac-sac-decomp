/* Dump__18ApeEmitterInstancei -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a label for the emitter instance, then dumps the common instance part.
 */

struct ApeEmitterInstance;

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeInstancei(struct ApeEmitterInstance *self, int level);
extern const char D_FE_00134EC8[];

void Dump__18ApeEmitterInstancei(struct ApeEmitterInstance *self, int level)
{
    Printf__6ApeLogPCce(D_FE_00134EC8);
    Dump__11ApeInstancei(self, level);
}

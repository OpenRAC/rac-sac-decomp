/* Dump__13ApeEmitterDefi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the kind of the definition to the log, then its common part.
 */

typedef struct ApeEmitterDef ApeEmitterDef;

extern const char D_FE_001349B8[];
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeIDefBasei(ApeEmitterDef *self, int level);

void Dump__13ApeEmitterDefi(ApeEmitterDef *self, int level)
{
    Printf__6ApeLogPCce(D_FE_001349B8);
    Dump__11ApeIDefBasei(self, level);
}

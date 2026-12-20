/* Dump__C6AMtx33 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Dumps a 3x3 matrix row by row through the vector dump, with a log line
 * after each row.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Dump__C4AMtx.c.
 */

struct AMtx33;
struct AVec3;
struct ApeLog;

extern char D_FE_0012FEB0[];
extern void Printf__6ApeLogPCce(void *log, ...);
extern void Dump__C5AVec3(const struct AVec3 *self);

void Dump__C6AMtx33(const struct AMtx33 *self)
{
    const char *base = (const char *)self;

    Dump__C5AVec3((const struct AVec3 *)base);
    Printf__6ApeLogPCce(D_FE_0012FEB0);
    Dump__C5AVec3((const struct AVec3 *)(base + 0x10));
    Printf__6ApeLogPCce(D_FE_0012FEB0);
    Dump__C5AVec3((const struct AVec3 *)(base + 0x20));
    Printf__6ApeLogPCce(D_FE_0012FEB0);
}

/* Dump__C6AMtx44 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Dumps a 4x4 matrix row by row through the vector dump, with a log line
 * after each row.
 */

struct AMtx44;
struct AVec4;
struct ApeLog;

extern char D_FE_0012FEB0[];
extern void Printf__6ApeLogPCce(void *log, ...);
extern void Dump__C5AVec4(const struct AVec4 *self);

void Dump__C6AMtx44(const struct AMtx44 *self)
{
    const char *base = (const char *)self;

    Dump__C5AVec4((const struct AVec4 *)base);
    Printf__6ApeLogPCce(D_FE_0012FEB0);
    Dump__C5AVec4((const struct AVec4 *)(base + 0x10));
    Printf__6ApeLogPCce(D_FE_0012FEB0);
    Dump__C5AVec4((const struct AVec4 *)(base + 0x20));
    Printf__6ApeLogPCce(D_FE_0012FEB0);
    Dump__C5AVec4((const struct AVec4 *)(base + 0x30));
    Printf__6ApeLogPCce(D_FE_0012FEB0);
}

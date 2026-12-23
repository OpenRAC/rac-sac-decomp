/* Dump__15ApeGeomInstancei -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a heading for the geometry instance and then the common instance dump.
 */

struct ApeLog;
struct ApeGeomInstance;

extern const char D_FE_00134D38[];
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeInstancei(struct ApeGeomInstance *self, int indent);

void Dump__15ApeGeomInstancei(struct ApeGeomInstance *self, int indent)
{
    Printf__6ApeLogPCce(D_FE_00134D38);
    Dump__11ApeInstancei(self, indent);
}

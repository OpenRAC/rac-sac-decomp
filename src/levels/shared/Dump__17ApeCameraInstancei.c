/* Dump__17ApeCameraInstancei -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the kind of the object, then the common part of all instances.
 */

struct ApeCameraInstance;

extern const char D_FE_00134FF8[];
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeInstancei(const struct ApeCameraInstance *self, int indent);

void Dump__17ApeCameraInstancei(const struct ApeCameraInstance *self, int indent)
{
    Printf__6ApeLogPCce(D_FE_00134FF8);
    Dump__11ApeInstancei(self, indent);
}

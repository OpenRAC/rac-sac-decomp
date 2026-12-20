/* BlasterAkimbo_Term__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills the blaster glow of the moby's data block and clears the owner's
 * counter.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_148728.c.
 */

struct Moby;
struct BlasterGlowVars;

extern void BlasterShared_KillBlasterGlow__FP15BlasterGlowVars(struct BlasterGlowVars *glow);

void BlasterAkimbo_Term__FP4Moby(struct Moby *obj)
{
    char *data;

    data = *(char **)((char *)obj + 0x58);
    BlasterShared_KillBlasterGlow__FP15BlasterGlowVars((struct BlasterGlowVars *)(data + 0x2C));
    *(int *)(*(char **)data + 0x3B8) = 0;
}

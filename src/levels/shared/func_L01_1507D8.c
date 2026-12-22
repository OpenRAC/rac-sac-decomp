/* func_L01_1507D8 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the region's embedded box to the emitter config refresh.
 *
 * Adapted from src/levels/shared/Contains__C12ApePVSRegionRC5AVec3.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

struct ApePVSRegion;
struct ApeAABox;
struct AVec3;

extern int CHUTE_RefreshConfig__FP19CHUTE_EmitterConfig(const struct ApeAABox *box, const struct AVec3 *object);

int func_L01_1507D8(const struct ApePVSRegion *region, const struct AVec3 *object)
{
    const struct ApeAABox *box = (const struct ApeAABox *)((const unsigned char *)region + 0x10);

    return CHUTE_RefreshConfig__FP19CHUTE_EmitterConfig(box, object);
}

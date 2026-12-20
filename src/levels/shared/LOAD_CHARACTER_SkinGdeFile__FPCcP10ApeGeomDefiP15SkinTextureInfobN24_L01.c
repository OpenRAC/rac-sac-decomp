/* LOAD_CHARACTER_SkinGdeFile__FPCcP10ApeGeomDefiP15SkinTextureInfobN24 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the first flag is set, loads the skin file into the geometry definition; always returns 0.
 */

struct ApeGeomDef;
struct SkinTextureInfo;

extern int func_L01_1B9F68(struct ApeGeomDef *geom, const char *name);

int LOAD_CHARACTER_SkinGdeFile__FPCcP10ApeGeomDefiP15SkinTextureInfobN24(
    const char *name, struct ApeGeomDef *geom, int index, struct SkinTextureInfo *info,
    int load, int flag2, int flag3)
{
    if (load) {
        if (func_L01_1B9F68(geom, name) == 0) {
            return 0;
        }
    }
    return 0;
}

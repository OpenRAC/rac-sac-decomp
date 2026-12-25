/* KABOOM_GetBuiltinMaterial__FP15KABOOM_Material22KABOOM_SortedBuiltinID -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in a KABOOM material from the built-in description with the given number.
 */

/* The four texture settings of a material, ready to draw with. */
typedef struct KABOOM_Material {
    unsigned int textures[4];               /* 0x00 */
} KABOOM_Material;

/* What a material is made from: texture numbers and their settings. */
typedef struct KABOOM_MaterialInfo {
    char pad_00[0x24];
} KABOOM_MaterialInfo;

extern KABOOM_MaterialInfo D_L01_003B1498[];
extern void func_L01_150828(KABOOM_Material *dst, const KABOOM_MaterialInfo *src);

void KABOOM_GetBuiltinMaterial__FP15KABOOM_Material22KABOOM_SortedBuiltinID(KABOOM_Material *material, int id)
{
    func_L01_150828(material, &D_L01_003B1498[id]);
}

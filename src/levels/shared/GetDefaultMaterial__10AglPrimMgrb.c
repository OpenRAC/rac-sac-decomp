/* GetDefaultMaterial__10AglPrimMgrb -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default material for a primitive, selecting the textured or
 * plain default from the flag.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0AFC30.c.
 */

extern void *GetDefault__14AglMaterialMgrQ214AglMaterialMgr19DefaultMaterialType(int type);void *GetDefaultMaterial__10AglPrimMgrb(int flag)
{
    void *mat;

    if (flag)
        mat = GetDefault__14AglMaterialMgrQ214AglMaterialMgr19DefaultMaterialType(4);
    else
        mat = GetDefault__14AglMaterialMgrQ214AglMaterialMgr19DefaultMaterialType(3);
    return mat;
}

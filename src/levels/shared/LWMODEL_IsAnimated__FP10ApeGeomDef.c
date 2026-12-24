/* LWMODEL_IsAnimated__FP10ApeGeomDef -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a geometry is skinned; a null geometry is not.
 */

typedef struct ApeGeomDef ApeGeomDef;

extern int IsSkinned__10ApeGeomDef(ApeGeomDef *self);

int LWMODEL_IsAnimated__FP10ApeGeomDef(ApeGeomDef *geom)
{
    if (geom != 0) {
        return IsSkinned__10ApeGeomDef(geom);
    }
    return 0;
}

/* Mask_CreateTroupe__FP10MaskTroupePC10ApeGeomDef -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the actor troupe for a mask and records the geometry definition
 * it was created from.
 */

struct ApeGeomDef;

struct MaskTroupe {
    char pad_00[0x1C];
    const struct ApeGeomDef *geom_def;  /* 0x1C */
};

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern char D_L01_002AD3B0[];

void Mask_CreateTroupe__FP10MaskTroupePC10ApeGeomDef(struct MaskTroupe *self, const struct ApeGeomDef *geom_def)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(self, D_L01_002AD3B0);
    self->geom_def = geom_def;
}

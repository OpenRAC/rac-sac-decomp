/* FlyingCar_CreateTroupe__FP16FlyingCar_TroupePC10ApeGeomDef -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the actor troupe for a flying car and records the geometry
 * definition it was created from.
 */

struct ApeGeomDef;

struct FlyingCar_Troupe {
    char pad_00[0x1C];
    const struct ApeGeomDef *geom_def;  /* 0x1C */
};

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern char D_L01_002ABED0[];

void FlyingCar_CreateTroupe__FP16FlyingCar_TroupePC10ApeGeomDef(struct FlyingCar_Troupe *self, const struct ApeGeomDef *geom_def)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(self, D_L01_002ABED0);
    self->geom_def = geom_def;
}

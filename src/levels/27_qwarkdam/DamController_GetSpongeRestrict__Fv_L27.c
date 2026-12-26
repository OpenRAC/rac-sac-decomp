/* DamController_GetSpongeRestrict__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

typedef struct DamFields {
    char pad[0x10];
    void *spongeRestrict;
} DamFields;

typedef struct DamCtrl {
    char pad[0x54];
    DamFields *fields;
} DamCtrl;

extern DamCtrl *g_damController_L27_20B730;

void *DamController_GetSpongeRestrict__Fv(void)
{
    return g_damController_L27_20B730->fields->spongeRestrict;
}

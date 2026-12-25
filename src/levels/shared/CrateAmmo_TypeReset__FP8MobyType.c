/* CrateAmmo_TypeReset__FP8MobyType -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the mark that the ammo crates have their geometry instance ids, then resets
 * the troupe.
 */

typedef struct CrateShared_Troupe {
    char pad_00[0x50];
    unsigned char idsAssigned;  /* 0x50 */
} CrateShared_Troupe;

struct MobyType;

extern CrateShared_Troupe g_crateAmmo;

extern void CrateShared_TroupeReset__FP18CrateShared_Troupe(CrateShared_Troupe *troupe);

void CrateAmmo_TypeReset__FP8MobyType(struct MobyType *type)
{
    g_crateAmmo.idsAssigned = 0;
    CrateShared_TroupeReset__FP18CrateShared_Troupe(&g_crateAmmo);
}

/* Crate_TypeUpdateBegin__FP8MobyType -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reassigns the crates' geometry instance ids on the first update, then updates the troupe.
 */

typedef struct MobyType MobyType;

typedef struct CrateShared_Troupe {
    char pad_00[0x50];
    unsigned char idsAssigned; /* 0x50 */
} CrateShared_Troupe;

extern CrateShared_Troupe g_crate;

extern void CrateShared_ReassignAPE_GeomInstIDs__FP18CrateShared_Troupe(CrateShared_Troupe *troupe);
extern void CrateShared_TroupeUpdate__FP18CrateShared_Troupe(CrateShared_Troupe *troupe);

void Crate_TypeUpdateBegin__FP8MobyType(MobyType *type)
{
    if (!g_crate.idsAssigned) {
        g_crate.idsAssigned = 1;
        CrateShared_ReassignAPE_GeomInstIDs__FP18CrateShared_Troupe(&g_crate);
    }
    CrateShared_TroupeUpdate__FP18CrateShared_Troupe(&g_crate);
}

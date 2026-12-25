/* Crate_TypeReset__FP8MobyType -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the byte at 0x50 of the plain crate troupe and resets the troupe.
 */

typedef struct CrateShared_Troupe {
    char pad_00[0x50];
    unsigned char field_50;     /* 0x50 */
} CrateShared_Troupe;

struct MobyType;

extern CrateShared_Troupe g_crate;

extern void CrateShared_TroupeReset__FP18CrateShared_Troupe(CrateShared_Troupe *troupe);

void Crate_TypeReset__FP8MobyType(struct MobyType *type)
{
    g_crate.field_50 = 0;
    CrateShared_TroupeReset__FP18CrateShared_Troupe(&g_crate);
}

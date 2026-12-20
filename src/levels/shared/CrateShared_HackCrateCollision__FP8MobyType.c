/* CrateShared_HackCrateCollision__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1CAC10.c.
 *
 * Visits each 0x34-byte form record of the moby type's counted array with
 * the hack-crate collision helper.
 */

struct Form {
    char pad0[0x34];
};

struct MobyType {
    char pad0[4];
    struct Form *forms_04;
    char pad1[0x48 - 8];
    unsigned char count_48;
};

extern void CrateShared_HackCrateCollision__FP8MobyForm(struct Form *form);

void CrateShared_HackCrateCollision__FP8MobyType(struct MobyType *type)
{
    struct Form *s0;
    struct Form *s1;

    s0 = type->forms_04;
    s1 = s0 + type->count_48;
    while (s0 != s1) {
        CrateShared_HackCrateCollision__FP8MobyForm(s0);
        s0++;
    }
}

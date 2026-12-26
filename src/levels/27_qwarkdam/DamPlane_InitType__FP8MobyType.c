/* DamPlane_InitType__FP8MobyType -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int g_L27_20BA3C;

typedef struct MobyType {
    char pad[0xC];
    int field;
} MobyType;

void DamPlane_InitType__FP8MobyType(MobyType *type)
{
    g_L27_20BA3C = type->field;
}

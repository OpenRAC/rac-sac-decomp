/* CorrectEndianShrub__FR5Shrub -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fixes the byte order of a shrub: its matrix, then its type reference.
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct Shrub {
    MATRIX4 matrix;                 /* 0x00 */
    struct ShrubType *type;         /* 0x40 */
} Shrub;

extern void CorrectEndianMatrix__FR7MATRIX4(MATRIX4 *matrix);
extern void ApeEndianSwap__H1Z9ShrubType_RPX01_v(struct ShrubType **pointer);

void CorrectEndianShrub__FR5Shrub(Shrub *shrub)
{
    CorrectEndianMatrix__FR7MATRIX4(&shrub->matrix);
    ApeEndianSwap__H1Z9ShrubType_RPX01_v(&shrub->type);
}

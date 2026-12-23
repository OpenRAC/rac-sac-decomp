/* Reticle_DrawImmediateQuarter__FPC4VEC3T0fffUiUifUiUif -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a quarter-textured reticle card, and an optional second one over it,
 * pushed off the surface along its normal.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern unsigned char D_L01_00254E38;
extern void *DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *pos, const VEC3 *normal, unsigned int material,
    float height, float width, unsigned int color, float angle);

void Reticle_DrawImmediateQuarter__FPC4VEC3T0fffUiUifUiUif(const VEC3 *pos, const VEC3 *normal, float offset,
    float width, float height, unsigned int innerMaterial, unsigned int innerColor, float innerAngle,
    unsigned int outerMaterial, unsigned int outerColor, float outerAngle)
{
    VEC3 center;

    if (D_L01_00254E38) {
        center.x = pos->x + normal->x * offset;
        center.y = pos->y + normal->y * offset;
        center.z = pos->z + normal->z * offset;
        DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif(&center, normal, innerMaterial, height, width, innerColor, innerAngle);
        if (outerMaterial != 0) {
            DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif(&center, normal, outerMaterial, height, width, outerColor, outerAngle);
        }
    }
}

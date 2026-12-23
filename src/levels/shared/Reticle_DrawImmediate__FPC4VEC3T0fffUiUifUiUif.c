/* Reticle_DrawImmediate__FPC4VEC3T0fffUiUifUiUif -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a reticle on a surface at once: a card moved off the surface along its
 * normal, and a second card at the same place when it has a texture.
 */

typedef struct { float x, y, z; } VEC3;

extern unsigned char D_L01_00254E38;

extern void DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *pos, const VEC3 *normal,
    unsigned int texture, float width, float height, unsigned int color, float angle);

void Reticle_DrawImmediate__FPC4VEC3T0fffUiUifUiUif(const VEC3 *pos, const VEC3 *normal, float offset,
    float height, float width, unsigned int texture, unsigned int color, float angle,
    unsigned int texture2, unsigned int color2, float angle2)
{
    if (D_L01_00254E38) {
        VEC3 center;

        center.x = pos->x + normal->x * offset;
        center.y = pos->y + normal->y * offset;
        center.z = pos->z + normal->z * offset;
        DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&center, normal, texture, width, height,
            color, angle);
        if (texture2 != 0) {
            DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&center, normal, texture2, width, height,
                color2, angle2);
        }
    }
}

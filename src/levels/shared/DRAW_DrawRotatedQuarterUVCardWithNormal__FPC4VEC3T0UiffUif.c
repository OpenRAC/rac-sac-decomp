/* DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a quarter-texture card facing along a normal, turned by an angle, and
 * returns the drawn mesh.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern float cosf(float x);
extern float sqrtf(float x);
extern void *DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUiff(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color, float sine, float cosine);

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

void *DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    return DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUiff(pos, normal, material, width, height, color, sine, cosine);
}

/* Reticle_RenderNormalQuarter__FP7ReticlePC4VEC3T1f -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the reticle state and draws its two layers as quarter-textured cards
 * facing along the surface normal.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct ReticleParams ReticleParams;

typedef struct Reticle {
    const ReticleParams *params; /* 0x00 */
    float innerAngle;           /* 0x04 */
    float outerAngle;           /* 0x08 */
    unsigned int state;         /* 0x0C */
    float timer;                /* 0x10 */
    int target;                 /* 0x14 */
    int targetType;             /* 0x18 */
    unsigned int innerMaterial; /* 0x1C */
    unsigned int outerMaterial; /* 0x20 */
    unsigned char locked;       /* 0x24 */
} Reticle;

extern unsigned char D_L01_00254E38;
extern void func_L01_0490C8(Reticle *self);
extern void Reticle_StateHandler__FP7ReticleRfT1RUiT3(Reticle *self, float *width, float *height,
    unsigned int *innerColor, unsigned int *outerColor);
extern void *DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *pos, const VEC3 *normal, unsigned int material,
    float height, float width, unsigned int color, float angle);

void Reticle_RenderNormalQuarter__FP7ReticlePC4VEC3T1f(Reticle *self, const VEC3 *pos, const VEC3 *normal, float offset)
{
    VEC3 center;
    float width;
    float height;
    unsigned int innerColor;
    unsigned int outerColor;

    if (D_L01_00254E38) {
        func_L01_0490C8(self);
        Reticle_StateHandler__FP7ReticleRfT1RUiT3(self, &width, &height, &innerColor, &outerColor);
        height *= 0.5f;
        width *= 0.5f;
        center.x = pos->x + normal->x * offset;
        center.y = pos->y + normal->y * offset;
        center.z = pos->z + normal->z * offset;
        DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif(&center, normal, self->innerMaterial, height, width, innerColor, self->innerAngle);
        if (self->outerMaterial != 0) {
            DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUif(&center, normal, self->outerMaterial, height, width, outerColor, self->outerAngle);
        }
    }
}

/* GetFocalLength__C19AglRenderTargetBase -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the focal length in pixels: half the viewport width divided by
 * the tangent of half the field of view.
 */

typedef struct AglRenderTargetBase {
    char pad_00[0x34];
    float fov;                  /* 0x34 */
    char pad_38[0xC];
    unsigned short width;       /* 0x44 */
} AglRenderTargetBase;

extern float tanf(float angle);

float GetFocalLength__C19AglRenderTargetBase(const AglRenderTargetBase *self)
{
    float width = self->width;
    float tangent = tanf(self->fov * 0.5f);

    return width * 0.5f / tangent;
}

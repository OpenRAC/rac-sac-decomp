/* ProjectPoint__19AglRenderTargetBaseR5AVec4RC5AVec3 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the render matrices, transforms a point by the render matrix and
 * maps the perspective-divided x and y into the unit viewport range.
 */

struct AglRenderTargetBase;
struct AVec3;

struct AVec4 {
    float x;    /* 0x00 */
    float y;    /* 0x04 */
    float z;    /* 0x08 */
    float w;    /* 0x0C */
};

extern void CalcRenderMatrices__19AglRenderTargetBase(struct AglRenderTargetBase *self);
extern void Mul__5AVec4RC5AVec3RC6AMtx44(struct AVec4 *self, const struct AVec3 *v, const void *m);

void ProjectPoint__19AglRenderTargetBaseR5AVec4RC5AVec3(struct AglRenderTargetBase *self, struct AVec4 *out,
                                                        const struct AVec3 *in)
{
    CalcRenderMatrices__19AglRenderTargetBase(self);
    Mul__5AVec4RC5AVec3RC6AMtx44(out, in, (char *)self + 0x180);
    out->x = (out->x / out->w + 1.0f) * 0.5f;
    out->y = (out->y / out->w - 1.0f) * -0.5f;
}

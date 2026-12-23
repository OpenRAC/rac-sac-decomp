/* UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec4 -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps a viewport point with its depth and w back to world space through the
 * inverse of the render matrix.
 */

typedef struct AMtx44 {
    float m[4][4];
} AMtx44;

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct AVec3 {
    float x, y, z, w;
} AVec3;

typedef struct AglRenderTargetBase {
    char pad_000[0x180];
    AMtx44 renderMtx;               /* 0x180 */
} AglRenderTargetBase;

extern void CalcRenderMatrices__19AglRenderTargetBase(AglRenderTargetBase *self);
extern AMtx44 Inv__6AMtx44RC6AMtx44(AMtx44 *self, const AMtx44 *m);
extern AVec4 *Mul__5AVec4RC5AVec4RC6AMtx44(AVec4 *self, const AVec4 *v, const AMtx44 *m);

static __inline__ void SetVec4(AVec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SetVec3(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void UnProjectPoint__19AglRenderTargetBaseR5AVec3RC5AVec4(AglRenderTargetBase *self, AVec3 *out, const AVec4 *in)
{
    AMtx44 inverse;

    CalcRenderMatrices__19AglRenderTargetBase(self);
    {
        Inv__6AMtx44RC6AMtx44(&inverse, &self->renderMtx);
    }
    {
        AVec4 clip;
        AVec4 world;

        SetVec4(&clip, (in->x * 2.0f - 1.0f) * in->w, (in->y * -2.0f + 1.0f) * in->w, in->z, in->w);
        Mul__5AVec4RC5AVec4RC6AMtx44(&world, &clip, &inverse);
        SetVec3(out, world.x, world.y, world.z);
    }
}

/* HoloLock_DrawEffect__FPC18DRAW_RenderContextPv -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the holographic lock effect: a mesh placed in front of the lock,
 * turned a quarter turn about its first axis and stretched.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX43 {
    VEC3 right;
    VEC3 forward;
    VEC3 up;
    VEC3 pos;
} MATRIX43;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
} MATRIX4;

typedef struct UV {
    float u;
    float v;
} UV;

#define LOCK_DEPTH_OFFSET 1.1f
#define LOCK_HEIGHT_OFFSET 0.0f

extern int D_L13_00316C9C;          /* texture */
extern void *D_L13_0025EDB4;        /* vertices */
extern const UV D_L13_00299E70;     /* texture scale */

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX4 *src);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(MATRIX4 *dst, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4__FP8MATRIX43PC8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX43 *a, const MATRIX4 *b);
extern void DRAW_DrawVertices__FPC17DRAW_VertexUVPosFUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const void *vertices, unsigned int count, const MATRIX43 *mtx, const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cull);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddScaled(VEC3 *dst, const VEC3 *dir, float scale)
{
    dst->x += dir->x * scale;
    dst->y += dir->y * scale;
    dst->z += dir->z * scale;
}

static __inline__ void ScaleVector(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void HoloLock_DrawEffect__FPC18DRAW_RenderContextPv(const void *context, void *data)
{
    const MATRIX4 *lock = (const MATRIX4 *)data;
    MATRIX43 mtx;
    MATRIX4 rotation;
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L13_00316C9C, 0, 0, 1, 1, 1, 3, 3, 0);
    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&mtx, lock);
    VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(&rotation, (const VEC3 *)&lock->right, -1.5707964f);
    VEC_MultiplyMatrix4__FP8MATRIX43PC8MATRIX43PC7MATRIX4(&mtx, &mtx, &rotation);
    CopyVector(&mtx.pos, &lock->pos);
    AddScaled(&mtx.pos, &mtx.up, LOCK_DEPTH_OFFSET);
    mtx.pos.y += LOCK_HEIGHT_OFFSET;
    ScaleVector(&mtx.right, 1.3f);
    ScaleVector(&mtx.forward, 1.3f);
    ScaleVector(&mtx.up, 2.0f);
    {
        UV offset = {0.0f, 0.0f};
        UV scale = D_L13_00299E70;

        DRAW_DrawVertices__FPC17DRAW_VertexUVPosFUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(D_L13_0025EDB4, 36, &mtx, &offset, &scale, 0x22FFFF33, material, 2);
    }
}

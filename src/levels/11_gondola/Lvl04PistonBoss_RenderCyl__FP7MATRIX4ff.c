/* Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the piston boss's cylinder in two layers, scaled from the given matrix,
 * with the texture scrolled by the angle and faded by the alpha.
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

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 right; /* 0x00 */
    VEC3 up; /* 0x0C */
    VEC3 forward; /* 0x18 */
    VEC3 pos; /* 0x24 */
} MATRIX43;

typedef struct UV {
    float u;
    float v;
} UV;

struct DRAW_VertexUVPos;

extern const struct DRAW_VertexUVPos *D_L11_00285320;
extern unsigned int D_L11_0028531C;
extern unsigned int D_L11_003CC64C;
extern unsigned int D_L11_003CC650;
extern const UV D_L11_002C61B8;
extern const UV D_L11_002C61C0;

struct DrawObj;
extern struct DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const struct DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset,
    const UV *scale, unsigned int color, unsigned int texture, int cullMode);

static __inline__ void Scale(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetOffset(UV *out, float turn)
{
    UV offset = { turn * 10.0f };

    *out = offset;
}

void Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(MATRIX4 *matrix, float angle, float alpha)
{
    MATRIX43 m;
    UV offset;
    unsigned int color;
    float turn;

    turn = (angle + 3.14159274f) / 6.28318548f;
    Scale(&m.forward, &matrix->forward, 5.5f);
    Scale(&m.right, &matrix->right, 1.20000005f);
    Scale(&m.up, &matrix->up, 1.20000005f);
    Copy(&m.pos, &matrix->pos);

    SetOffset(&offset, turn);
    color = ((int)(alpha * 100.0f) << 24) | 0xFFFFFF;

    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L11_00285320, D_L11_0028531C, &m, &offset, &D_L11_002C61B8, color, D_L11_003CC64C, 2);
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L11_00285320, D_L11_0028531C, &m, &offset, &D_L11_002C61C0, color, D_L11_003CC650, 2);
}

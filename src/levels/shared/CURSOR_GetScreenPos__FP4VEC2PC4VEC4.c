/* CURSOR_GetScreenPos__FP4VEC2PC4VEC4 -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Projects a point of the world on the screen, both coordinates from zero to one.
 * Returns 0 when the depth of the point is below one. Every value of the view is
 * fetched on its own, those that are not needed here included.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                  /* 0x00 */
    float view[4][4];               /* 0x40 */
    char pad_80[0x40];
    VEC3 center;                    /* 0xC0 */
    float limitX;                   /* 0xCC */
    float limitY;                   /* 0xD0 */
    float scaleX;                   /* 0xD4 */
    float scaleY;                   /* 0xD8 */
} DRAW_RenderContext;

extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);

int CURSOR_GetScreenPos__FP4VEC2PC4VEC4(VEC2 *screen, const VEC4 *world)
{
    float centerX = DRAW_GetRenderContext__Fb(0)->center.x;
    float centerY = DRAW_GetRenderContext__Fb(0)->center.y;
    float centerZ = DRAW_GetRenderContext__Fb(0)->center.z;
    float limitX = DRAW_GetRenderContext__Fb(0)->limitX;
    float limitY = DRAW_GetRenderContext__Fb(0)->limitY;
    float scaleX = DRAW_GetRenderContext__Fb(0)->scaleX;
    float scaleY = DRAW_GetRenderContext__Fb(0)->scaleY;
    float m00 = DRAW_GetRenderContext__Fb(0)->m[0][0];
    float m01 = DRAW_GetRenderContext__Fb(0)->m[0][1];
    float m02 = DRAW_GetRenderContext__Fb(0)->m[0][2];
    float m03 = DRAW_GetRenderContext__Fb(0)->m[0][3];
    float m10 = DRAW_GetRenderContext__Fb(0)->m[1][0];
    float m11 = DRAW_GetRenderContext__Fb(0)->m[1][1];
    float m12 = DRAW_GetRenderContext__Fb(0)->m[1][2];
    float m13 = DRAW_GetRenderContext__Fb(0)->m[1][3];
    float m20 = DRAW_GetRenderContext__Fb(0)->m[2][0];
    float m21 = DRAW_GetRenderContext__Fb(0)->m[2][1];
    float m22 = DRAW_GetRenderContext__Fb(0)->m[2][2];
    float m23 = DRAW_GetRenderContext__Fb(0)->m[2][3];
    float m30 = DRAW_GetRenderContext__Fb(0)->m[3][0];
    float m31 = DRAW_GetRenderContext__Fb(0)->m[3][1];
    float m32 = DRAW_GetRenderContext__Fb(0)->m[3][2];
    float m33 = DRAW_GetRenderContext__Fb(0)->m[3][3];
    float x = world->x * m00 + world->y * m10 + world->z * m20 + m30;
    float y = world->x * m01 + world->y * m11 + world->z * m21 + m31;
    float w = world->x * m03 + world->y * m13 + world->z * m23 + m33;

    if (!(w < 1.0f)) {
        float inverse = 1.0f / w;

        screen->x = (centerX + x * inverse) / 480.0f;
        screen->y = (centerY + y * inverse) / 272.0f;
        return 1;
    }
    return 0;
}

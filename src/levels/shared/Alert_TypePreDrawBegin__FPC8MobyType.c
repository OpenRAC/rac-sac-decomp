/* Alert_TypePreDrawBegin__FPC8MobyType -- 1320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the alert notifications whose enemy is off the screen: an arrow at the
 * edge of the screen that points to the enemy, with an icon on top of it.
 * The view limits and scales are fetched with the projection but not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct AlertNotification {
    int timer;                   /* 0x00 */
    int type;                    /* 0x04 */
    struct Moby *moby;           /* 0x08 */
} AlertNotification;

typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX, centerY, centerZ;        /* 0xC0 */
    float limitX, limitY;                   /* 0xCC */
    float scaleX, scaleY;                   /* 0xD4 */
} DRAW_RenderContext;

typedef struct ScreenVert {
    int uv;                                 /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, w;                       /* 0x08 */
} ScreenVert;

extern AlertNotification D_L01_003B1708[4];
extern unsigned int D_L01_003B16F8;
extern unsigned int D_L01_003B16FC;
extern unsigned int D_L01_003B1700;

extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const struct Moby *moby, VEC3 *out, int predict,
                                                     int useBone);
extern int DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3 *center, float radius);
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material,
                                                                const void *ext);

#define PUT_QUAD(vert, X0, Y0, X1, Y1, Z, UV) \
    do {                                      \
        do {                                  \
            (vert)[0].uv = 0;                 \
            (vert)[0].x = (X0);               \
            (vert)[0].y = (Y0);               \
            (vert)[0].z = (Z);                \
            (vert)[0].color = 0xFFFFFFFF;     \
        } while (0);                          \
        do {                                  \
            ScreenVert *corner = (vert) + 1;  \
                                              \
            corner->uv = (UV);                \
            corner->color = 0xFFFFFFFF;       \
            corner->x = (X1);                 \
            corner->y = (Y1);                 \
            corner->z = (Z);                  \
        } while (0);                          \
    } while (0)

void Alert_TypePreDrawBegin__FPC8MobyType(const struct MobyType *type)
{
    float centerX = DRAW_GetRenderContext__Fb(0)->centerX;
    float centerY = DRAW_GetRenderContext__Fb(0)->centerY;
    float centerZ = DRAW_GetRenderContext__Fb(0)->centerZ;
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
    VEC3 pos;
    int width;
    int height;
    int uv;
    int i;

    DRAW_GetTextureSize__FPiT0i(&width, &height, D_L01_003B16F8 >> 20);
    uv = width | height << 16;

    for (i = 0; i < 4; i++) {
        ScreenVert *vert;
        int x, y, z;
        int left, top, right, bottom;
        int side;

        if (D_L01_003B1708[i].moby == 0)
            continue;
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(D_L01_003B1708[i].moby, &pos, 0, 0);
        if (DISPLAY_IsSphereVisible__FPC4VEC3f(&pos, 0.25f)) {
            D_L01_003B1708[i].moby = 0;
            continue;
        }

        vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, D_L01_003B16F8, 0);
        if (vert == 0)
            break;

        x = 0;
        y = 0;
        z = 0;
        do {
            float px = pos.x * m00 + pos.y * m10 + pos.z * m20 + m30;
            float py = pos.x * m01 + pos.y * m11 + pos.z * m21 + m31;
            float pz = pos.x * m02 + pos.y * m12 + pos.z * m22 + m32;
            float pw = pos.x * m03 + pos.y * m13 + pos.z * m23 + m33;

            if (!(pw < -100000.0f)) {
                float inv = 1.0f / pw;

                x = centerX + px * inv;
                y = centerY + py * inv;
                z = centerZ + pz * inv;
            }
        } while (0);

        if (z < 0) {
            x = 480 - x;
            y = 241;
        }
        side = 4;
        if (x < 32) {
            side = 2;
            x = 32;
        } else if (x > 448) {
            side = 3;
            x = 448;
        }
        if (y < 32) {
            side = 0;
            y = 32;
        } else if (y > 240) {
            side = 1;
            y = 240;
        }

        z = 0xFFF0 + i * 2;
        left = x - 32;
        top = y - 32;
        right = x + 32;
        bottom = y + 32;
        if (side == 3)
            PUT_QUAD(vert, left, top, right, bottom, z, uv);
        else if (side == 0)
            PUT_QUAD(vert, left, bottom, right, top, z, uv);
        else if (side == 1)
            PUT_QUAD(vert, right, top, left, bottom, z, uv);
        else
            PUT_QUAD(vert, right, bottom, left, top, z, uv);

        vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(
            2, D_L01_003B1708[i].type == 0 ? D_L01_003B16FC : D_L01_003B1700, 0);
        if (vert == 0)
            break;
        PUT_QUAD(vert, left, top, right, bottom, z + 1, uv);
    }
}

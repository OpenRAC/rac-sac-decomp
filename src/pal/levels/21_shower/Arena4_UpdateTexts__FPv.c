/* Arena4_UpdateTexts__FPv -- 1288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the texts floating in the arena at their place on the screen, fading and rising,
 * and drops the ones whose time is over. As in the retail code, the render context is fetched
 * four more times for values that are never used (taken here to be the limits and scales), and
 * a dropped text is replaced by the entry just past the last one, before the count goes down;
 * with all four entries in use that entry lies behind the tables.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX, centerY, centerZ;        /* 0xC0 */
    float limitX, limitY;                   /* 0xCC */
    float scaleX, scaleY;                   /* 0xD4 */
} DRAW_RenderContext;

extern struct {
    unsigned int count;
} D_L21_0028D1BC;
extern VEC3 D_L21_003D2880[];               /* positions */
extern int D_L21_0028D1C0[];                /* text ids */
extern float D_L21_0028D1D0[];              /* remaining times */
extern float D_L21_0028D1E0[];              /* scales */
extern unsigned int D_L21_002CC2A8;         /* the text color */

extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Arena4_UpdateTexts__FPv(void *unused)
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
    unsigned int i;

    for (i = 0; i < D_L21_0028D1BC.count; i++) {
        int x, y, z;

        do {
            float sx = D_L21_003D2880[i].x * m00 + D_L21_003D2880[i].y * m10 + D_L21_003D2880[i].z * m20 + m30;
            float sy = D_L21_003D2880[i].x * m01 + D_L21_003D2880[i].y * m11 + D_L21_003D2880[i].z * m21 + m31;
            float sz = D_L21_003D2880[i].x * m02 + D_L21_003D2880[i].y * m12 + D_L21_003D2880[i].z * m22 + m32;
            float w = D_L21_003D2880[i].x * m03 + D_L21_003D2880[i].y * m13 + D_L21_003D2880[i].z * m23 + m33;
            float inv;

            if (w < 1.0f)
                goto hidden;
            inv = 1.0f / w;
            x = centerX + sx * inv;
            y = centerY + sy * inv;
            z = centerZ + sz * inv;
        } while (0);
        {
            float scale;
            float lo;
            float hi;

            HUD_FontSetColor__FUi((D_L21_002CC2A8 & 0xFFFFFF) | (unsigned int)(D_L21_0028D1D0[i] / 125.0f * 255.0f) << 24);
            lo = 1.0f;
            hi = 3.0f;
            scale = z * (12.0f / 65535.0f) * D_L21_0028D1E0[i];
            scale = *Clamp(&scale, &lo, &hi);
            HUD_FontPrintCenterScaled__FssPCcff(x, y, GetStr__Fi(D_L21_0028D1C0[i]), scale, scale);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
        }
    hidden:
        D_L21_003D2880[i].y += 1.5f * (1.0f / 50.0f);
        if (D_L21_0028D1D0[i] != 0.0f) {
            D_L21_0028D1D0[i] -= 1.0f;
            if (D_L21_0028D1D0[i] == 0.0f) {
                D_L21_0028D1D0[i] = D_L21_0028D1D0[D_L21_0028D1BC.count];
                Copy(&D_L21_003D2880[i], &D_L21_003D2880[D_L21_0028D1BC.count]);
                D_L21_0028D1C0[i] = D_L21_0028D1C0[D_L21_0028D1BC.count];
                D_L21_0028D1BC.count--;
                i--;
            }
        }
    }
}

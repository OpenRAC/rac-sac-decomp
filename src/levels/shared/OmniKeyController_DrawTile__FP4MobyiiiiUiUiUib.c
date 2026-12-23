/* OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one textured rectangle of the tile minigame on the screen, moved by the
 * screen shake if asked for.
 */

typedef struct OmniKeyData {
    char pad_000[0xAC8];
    float shakeX;                   /* 0xAC8 */
    float shakeY;                   /* 0xACC */
} OmniKeyData;

typedef struct Moby {
    char pad_00[0x58];
    OmniKeyData *data;              /* 0x58 */
} Moby;

typedef struct ScreenVert {
    int uv;                         /* 0x00 */
    unsigned int color;             /* 0x04 */
    short x, y, z, w;               /* 0x08 */
} ScreenVert;

extern unsigned int D_L04_003D14EC;
extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);

#define PUT(vert, uvValue, left, top, tint) \
    do {                                    \
        ScreenVert *corner = (vert);        \
                                            \
        corner->uv = (uvValue);             \
        corner->x = (left);                 \
        corner->y = (top);                  \
        corner->z = -1;                     \
        corner->color = (tint);             \
    } while (0)

#define PUT_END(vert, uvValue, left, top, tint) \
    do {                                    \
        ScreenVert *corner = (vert);        \
                                            \
        corner->uv = (uvValue);             \
        corner->color = (tint);             \
        corner->x = (left);                 \
        corner->y = (top);                  \
        corner->z = -1;                     \
    } while (0)

void OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(Moby *self, int x, int y, int w, int h,
                                                    unsigned int color, unsigned int material,
                                                    unsigned int texture, unsigned char shake)
{
    int width;
    int height;
    int uv;
    unsigned int textured;
    ScreenVert *vert;

    DRAW_SetMaterialLayer__FUi10DRAW_Layer(D_L04_003D14EC, 30);
    textured = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[texture]);
    DRAW_GetTextureSize__FPiT0i(&width, &height, textured >> 20);
    vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, textured, 0);
    if (vert != 0) {
        uv = width | height << 16;
        if (shake) {
            x += (int)self->data->shakeX;
            y += (int)self->data->shakeY;
            PUT(vert, 0, x, y, color);
            PUT_END(vert + 1, uv, x + w, y + h, color);
        } else {
            PUT(vert, 0, x, y, color);
            PUT_END(vert + 1, uv, x + w, y + h, color);
        }
    }
}

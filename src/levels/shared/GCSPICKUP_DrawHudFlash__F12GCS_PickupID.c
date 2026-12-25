/* GCSPICKUP_DrawHudFlash__F12GCS_PickupID -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flash over the counter of a pickup type on the HUD, a card that grows
 * with the strength of the flash.
 */

typedef struct ScreenVert {
    int uv;                                 /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, w;                       /* 0x08 */
} ScreenVert;

typedef struct PickupConfig {
    char pad_00[0x64];
    float flashSize;                        /* 0x64 */
    int x;                                  /* 0x68 */
    int y;                                  /* 0x6C */
    int width;                              /* 0x70 */
    int height;                             /* 0x74 */
    unsigned int color;                     /* 0x78 */
} PickupConfig;

typedef struct PickupType {
    char pad_00[0x34];
    float flash;                            /* 0x34 */
    char pad_38[4];
} PickupType;

extern PickupType g_gcspickup[];
extern PickupConfig D_L24_0035D1A0[];
extern unsigned int D_L24_0035D198;
extern int D_L24_002D358C;
extern int D_L24_00226B1C;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);

#define PUT_NEAR_CORNER(v, t, c, px, py) do { \
    ScreenVert *corner = (v); \
    corner->uv = (t); \
    corner->x = (px); \
    corner->y = (py); \
    corner->z = -1; \
    corner->color = (c); \
} while (0)

#define PUT_FAR_CORNER(v, t, c, px, py) do { \
    ScreenVert *corner = (v); \
    corner->uv = (t); \
    corner->color = (c); \
    corner->x = (px); \
    corner->y = (py); \
    corner->z = -1; \
} while (0)

/* A card is drawn from two opposite corners. */
#define PUT_CARD(v, t, c, x0, y0, x1, y1) do { \
    PUT_NEAR_CORNER((v), 0, c, x0, y0); \
    PUT_FAR_CORNER((v) + 1, t, c, x1, y1); \
} while (0)

void GCSPICKUP_DrawHudFlash__F12GCS_PickupID(int id)
{
    const PickupType *type = &g_gcspickup[id];
    const PickupConfig *config = &D_L24_0035D1A0[id];
    int size = (int)(type->flash * config->flashSize);

    if (size > 0) {
        int width = (config->width + size) / 3;
        int height = (config->height + size) / 3;
        int x = config->x / 3;
        int y = config->y / 3;
        int left = x - width;
        int right = x + width;
        int top = y - height;
        int bottom = y + height;
        int texture = D_L24_002D358C;
        ScreenVert *vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2,
            DRAW_SetMaterialTexHandle__FUii(D_L24_0035D198, texture), 0);

        if (vert != 0) {
            int texWidth;
            int texHeight;
            int uv;
            unsigned int color;

            DRAW_GetTextureSize__FPiT0i(&texWidth, &texHeight, texture);
            uv = texWidth | texHeight << 16;
            color = config->color;
            top *= D_L24_00226B1C;
            bottom *= D_L24_00226B1C;
            left *= D_L24_00226B1C;
            right *= D_L24_00226B1C;
            PUT_CARD(vert, uv, color, left, top, right, bottom);
        }
    }
}

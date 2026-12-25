/* GAMEMAP_PaintFogArea__FP17HUD_BoundingBox16Ui -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clamps a box to the 512 by 512 fog map and sets every fog bit inside it to
 * the given value. The bottom edge is limited by a test of the top edge, as
 * the retail code does.
 */

typedef struct HUD_BoundingBox16 {
    int left;       /* 0x00 */
    int top;        /* 0x04 */
    int right;      /* 0x08 */
    int bottom;     /* 0x0C */
} HUD_BoundingBox16;

extern unsigned char D_FE_001B2AC0[];
extern int GAMEMAP_IsMapValid__Fv(void);

static __inline__ void SetFogBit(unsigned short x, unsigned short y, unsigned int value)
{
    unsigned short row = y << 6;
    unsigned short index = x >> 3;
    unsigned char bit = 7 - (x & 7);

    index += row;
    D_FE_001B2AC0[index] = (D_FE_001B2AC0[index] & ~(1 << bit)) | (value << bit);
}

void GAMEMAP_PaintFogArea__FP17HUD_BoundingBox16Ui(HUD_BoundingBox16 *box, unsigned int value)
{
    unsigned short x;
    unsigned short y;

    if (GAMEMAP_IsMapValid__Fv()) {
        box->top = box->top > -1 ? box->top : 0;
        box->bottom = box->top <= 0x200 ? box->bottom : 0x200;
        box->left = box->left > -1 ? box->left : 0;
        box->right = box->right <= 0x200 ? box->right : 0x200;
        for (y = box->top; y < (unsigned short)box->bottom; y++) {
            for (x = box->left; x < (unsigned short)box->right; x++) {
                SetFogBit(x, y, value);
            }
        }
    }
}

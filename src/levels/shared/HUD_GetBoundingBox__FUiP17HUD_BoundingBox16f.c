/* HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks a widget up in the loaded HUD block and reads its bounding box at a time of its animation.
 * The original compares the time with zero twice, before the conversion to fixed
 * point and again inside it.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
} HUD_BoundingBox16;

extern char *D_FE_000FB47C;
extern unsigned char D_FE_000FB461;
extern void HUD_ParseBoundingBox__FPUiPiN31f(unsigned int *data, int *left, int *top, int *right, int *bottom,
                                             float time);

/* Converts to fixed point, 0x800 being one. */
static __inline__ int ToFixed(float value)
{
    int whole;

    if (value == 1.0f) {
        return 0x800;
    }
    if (value == 0.0f) {
        return 0;
    }
    whole = (int)value;
    return (int)((value - (float)whole) * 2047.0f) | (whole << 11);
}

int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time)
{
    char *data;
    unsigned int *p;
    unsigned int wide;
    unsigned int skip;
    int frame;

    if (widget == 0xFFFFFFFF) {
        return 0;
    }
    data = D_FE_000FB47C;
    if (data == 0) {
        return 0;
    }
    wide = *(unsigned int *)(data + 4) & 1;
    D_FE_000FB461 = wide;
    if (*(unsigned int *)(data + 4) & 2) {
        p = (unsigned int *)(data + 0x10);
        if (D_FE_000FB461) {
            p = (unsigned int *)(data + 0x14);
        }
        skip = *p++;
        p += skip;
        if (D_FE_000FB461) {
            p++;
        }
        if (widget < *p++) {
            p = (unsigned int *)p[widget];
            if (D_FE_000FB461) {
                p++;
            }
            if (*p++ >> 29 == 2) {
                frame = time == 0.0f ? 0 : ToFixed(time);
                HUD_ParseBoundingBox__FPUiPiN31f(p, &box->left, &box->top, &box->right, &box->bottom, frame);
                return 1;
            }
        }
    }
    return 0;
}

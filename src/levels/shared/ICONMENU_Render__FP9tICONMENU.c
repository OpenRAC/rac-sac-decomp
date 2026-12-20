/* ICONMENU_Render__FP9tICONMENU -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the visible ring of 0x1C-byte icon slots inside the menu's scissor
 * box and draws each slot's icon and its optional small overlay icon.
 *
 * LEVEL_01:0x0D8C48 -- walks a ring of 0x1C-byte entries and draws each one's primary and optional secondary parts.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D8C48.c.
 */
typedef struct HUD_BoundingBox16 {
    int w[4];
} HUD_BoundingBox16;

typedef struct Entry {
    unsigned char flag;     /* 0x00 */
    char pad_01[3];
    int a;                  /* 0x04 */
    int b;                  /* 0x08 */
    int pad_0C[4];
} Entry;

typedef struct tICONMENU {
    Entry *tab;             /* 0x00 */
    int count;              /* 0x04 */
    int p2;                 /* 0x08 */
    int p3;                 /* 0x0C */
    char pad_10[0x58 - 0x10];
    char box[1];            /* 0x58 */
} tICONMENU;

extern void func_L01_0B1368(int count, int a, int b, int *start, int *end);
extern int func_L01_0B13E8(int count, int a);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(void *p);
extern void ICONMENU_CalculateSlotBoxAndColor__FP9tICONMENUUiP17HUD_BoundingBox16PUi(tICONMENU *o, int idx, HUD_BoundingBox16 *r, int *color);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(int h, HUD_BoundingBox16 *r, int color);
extern void SetWidth__17HUD_BoundingBox16i(HUD_BoundingBox16 *r, int v);
extern void SetHeight__17HUD_BoundingBox16i(HUD_BoundingBox16 *r, int v);
extern void SetCenterX__17HUD_BoundingBox16i(HUD_BoundingBox16 *r, int v);
extern void SetCenterY__17HUD_BoundingBox16i(HUD_BoundingBox16 *r, int v);
extern void HUD_DisableScissoring__Fv(void);

void ICONMENU_Render__FP9tICONMENU(tICONMENU *self)
{
    HUD_BoundingBox16 r;
    HUD_BoundingBox16 b;
    int start;
    int end;
    int color;
    int idx;
    int first;
    int i;
    int done;
    Entry *e;
    int c;
    int x;
    int y;

    if (self->count != 0) {
        start = 0;
        end = 0;
        done = 0;
        func_L01_0B1368(self->count, self->p2, self->p3, &start, &end);
        first = func_L01_0B13E8(self->count, self->p2);
        HUD_SetScissoring__FP17HUD_BoundingBox16(self->box);
        idx = first;
        i = start;
        do {
            c = 0xFF808080;
            e = self->tab + i;
            ICONMENU_CalculateSlotBoxAndColor__FP9tICONMENUUiP17HUD_BoundingBox16PUi(self, idx, &r, &color);
            if (e->flag)
                c = color;
            HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(e->a, &r, c);
            if (e->b != 0) {
                b = r;
                x = r.w[2];
                y = r.w[3];
                SetWidth__17HUD_BoundingBox16i(&b, 8);
                x -= 4;
                SetHeight__17HUD_BoundingBox16i(&b, 0x10);
                y -= 8;
                SetCenterX__17HUD_BoundingBox16i(&b, x);
                SetCenterY__17HUD_BoundingBox16i(&b, y);
                HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(e->b, &b, c);
            }
            idx++;
            if (i == end)
                done = 1;
            i++;
            if (i >= self->count)
                i = 0;
        } while (!done);
        HUD_DisableScissoring__Fv();
    }
}

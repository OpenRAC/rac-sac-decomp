/* func_FE_032BA0 -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a debug glyph table and two text panels depending on global flags.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B02C0.c.
 */
extern void *memset(void *p, int c, unsigned int n);

typedef struct {
    int x;
    int y;
    int w;
    int h;
    int pad10;
    int tex;
    int rest[15];
} Panel;

typedef union {
    char buf[16];
    Panel q;
    struct {
        char pad[16];
        Panel p;
    } s;
} Scratch;

extern unsigned char D_FE_000FB664;
extern unsigned char D_FE_000FB665;
extern unsigned char D_FE_000FB65C;
extern int D_FE_000FB660;
extern char D_FE_0011E390[];

extern void *GetFontTextureID__14DrawObjManagerUi(unsigned int index);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(void *tex, short a, short b, short c, short d, unsigned int col);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, char *s);
extern int GetStr__Fi(int id);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(Panel *p);
extern void HUD_FontSetColor__FUi(unsigned int col);

void func_FE_032BA0(void)
{
    Scratch u;

    if (D_FE_000FB664) {
        HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(GetFontTextureID__14DrawObjManagerUi(0), 0, 0, 0x100, 0x100, 0xFFFFFFFF);
    } else {
        unsigned int i, j;

        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                u.buf[0] = j + i * 16;
                u.buf[1] = 0;
                HUD_FontPrintLeft__FssPCc(16 + j * 16, i * 16 - 8, u.buf);
            }
        }
        u.buf[0] = D_FE_000FB65C;
        u.buf[1] = 0;
        HUD_FontPrintLeft__FssPCc(0x190, 0xC8, u.buf);
        memset(&u.s.p, 0, sizeof(Panel));
        u.s.p.x = 0x10;
        u.s.p.y = 0xD0;
        u.s.p.w = 0x1D0;
        u.s.p.h = 0x100;
        u.s.p.tex = GetStr__Fi(D_FE_000FB660);
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&u.s.p);
    }
    HUD_FontSetColor__FUi(0xFF80FF80);
    if (D_FE_000FB665) {
        memset(&u.q, 0, sizeof(Panel));
        u.q.x = 0xF0;
        u.q.y = 0x88;
        u.q.w = 0x1E0;
        u.q.h = 0x110;
        u.q.tex = (int)D_FE_0011E390;
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&u.q);
    }
}

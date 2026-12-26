/* RENDEREFFECT_DoFilmNoise__Fv -- 1200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws film noise over the whole screen: four vertical lines and five random
 * strands. The first call fills the large strand and all four lines with random
 * values. Every call then renews one of the four strands and one line, and once in
 * sixteen calls the large strand is created anew or removed. All lines drift
 * sideways by a random step and all strands are shaken before they are drawn.
 *
 * The retail code also counts to four without a loop body before the first strand
 * is filled, so its index lands on the large strand that lies behind the four in
 * memory.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/RENDEREFFECT_DoFilmNoise__Fv.c.
 */

typedef struct VLINES {
    short startX, startY, startZ;   /* 0x00 */
    short endX, endY, endZ;         /* 0x06 */
    unsigned int color;             /* 0x0C */
} VLINES;

typedef struct PUBE {
    unsigned int count;     /* 0x00 */
    char pad_04[0x18C];
} PUBE;

extern PUBE g_PUBES[4];
extern PUBE g_MONSTERPUBE;
extern VLINES g_VLINES[4];
extern unsigned char D_L01_00255085;
extern int rand(void);
extern void GenerateNewPube__FP4PUBEUiUif(PUBE *strand, unsigned int kink, unsigned int length, float speed);
extern void JigglePube__FP4PUBE(PUBE *strand);
extern void DrawPube__FP4PUBE(PUBE *strand);
extern void DrawVLINE__FP6VLINES(VLINES *line);

void RENDEREFFECT_DoFilmNoise__Fv(void)
{
    unsigned int i;

    if (D_L01_00255085) {
        for (i = 0; i < 4; i++)
            ;
        GenerateNewPube__FP4PUBEUiUif(&g_PUBES[i], rand() % 32 + 8, rand() % 32 + 16, 10000.0f);
        for (i = 0; i < 4; i++) {
            unsigned int x = (rand() >> 4) % 480;
            unsigned char gray;
            unsigned int alpha;

            g_VLINES[i].startX = x;
            g_VLINES[i].startY = 0;
            g_VLINES[i].startZ = 0;
            g_VLINES[i].endX = x;
            g_VLINES[i].endY = 272;
            g_VLINES[i].endZ = 0;
            gray = (rand() >> 4) % 255;
            alpha = 0;
            if (((rand() >> 4) & 7) == 0)
                alpha = (rand() >> 4) % 128 + 32;
            g_VLINES[i].color = gray | (gray << 8) | (gray << 16) | (alpha << 24);
        }
        D_L01_00255085 = 0;
    }

    {
        unsigned int strand = (rand() >> 4) % 4;

        GenerateNewPube__FP4PUBEUiUif(&g_PUBES[strand], rand() % 32 + 8, rand() % 8 + 4, 10000.0f);
    }
    i = (rand() >> 4) % 4;
    {
        unsigned int x = (rand() >> 4) % 480;
        unsigned char gray;
        unsigned char alpha;

        g_VLINES[i].startX = x;
        g_VLINES[i].startY = 0;
        g_VLINES[i].startZ = 0;
        g_VLINES[i].endX = x;
        g_VLINES[i].endY = 272;
        g_VLINES[i].endZ = 0;
        gray = (rand() >> 4) % 255;
        alpha = 0;
        if (((rand() >> 4) & 7) == 0)
            alpha = (rand() >> 4) % 64 + 32;
        g_VLINES[i].color = gray | (gray << 8) | (gray << 16) | (alpha << 24);
    }

    if (((rand() >> 4) & 15) == 0) {
        if (g_MONSTERPUBE.count == 0) {
            GenerateNewPube__FP4PUBEUiUif(&g_MONSTERPUBE, rand() % 32 + 12, rand() % 32 + 32, 10000.0f);
        } else {
            g_MONSTERPUBE.count = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        int drift = (int)((float)((rand() >> 4) % 200 - 100) / 50.0f);

        g_VLINES[i].startX += drift;
        g_VLINES[i].endX += drift;
        DrawVLINE__FP6VLINES(&g_VLINES[i]);
    }
    for (i = 0; i < 4; i++) {
        JigglePube__FP4PUBE(&g_PUBES[i]);
        DrawPube__FP4PUBE(&g_PUBES[i]);
    }
    JigglePube__FP4PUBE(&g_MONSTERPUBE);
    DrawPube__FP4PUBE(&g_MONSTERPUBE);
}

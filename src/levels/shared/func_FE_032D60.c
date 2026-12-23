/* func_FE_032D60 -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws two test icons: a still one, and one that moves, scales and changes colour from
 * frame to frame along a small table of directions.
 */

extern void HUD_DrawIconSimple__FUissUsUsUi(unsigned int icon, short x, short y, unsigned short w,
                                            unsigned short h, unsigned int color);
extern void HUD_DrawIcon__FUissUsUsffUiUiUiUif(unsigned int icon, short x, short y, unsigned short w,
                                               unsigned short h, float u, float v, unsigned int color0,
                                               unsigned int color1, unsigned int color2,
                                               unsigned int color3, float angle);

extern int g_iconIdCop;
extern int D_FE_001444C0;           /* icon shown */
extern int D_FE_001444C4;           /* icon chosen */
extern int D_FE_001444C8;           /* frames left in the step */
extern int D_FE_001444CC;           /* frame counter set */
extern int D_FE_000FB668;           /* frames per step */
extern int D_FE_000FB66C;           /* step */
extern float D_FE_000FB670;         /* horizontal offset */
extern float D_FE_000FB674;         /* vertical offset */
extern float D_FE_000FB678;         /* offset speed */
extern float D_FE_000FB67C;         /* angle speed */
extern float D_FE_000FB680;         /* angle */
extern unsigned char D_FE_000FB684; /* colour level */
extern unsigned char D_FE_000FB685; /* colour speed */

static __inline__ void Limit(int *value, const int *low, const int *high)
{
    *value = *value > *high ? *low : *value;
}

void func_FE_032D60(void)
{
    if (D_FE_001444C4 == 0) {
        D_FE_001444C4 = 1;
        D_FE_001444C0 = g_iconIdCop;
    }
    HUD_DrawIconSimple__FUissUsUsUi(D_FE_001444C0, 100, 100, 32, 32, 0xFFFFFFFF);
    if (D_FE_001444CC == 0) {
        D_FE_001444CC = 1;
        D_FE_001444C8 = D_FE_000FB668;
    }
    {
        float move[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f
        };
        float turn[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f };

        if (--D_FE_001444C8 == 0) {
            D_FE_001444C8 = D_FE_000FB668;
            D_FE_000FB66C += 2;
            {
                int low = 0;
                int high = 15;

                Limit(&D_FE_000FB66C, &low, &high);
            }
        }
        D_FE_000FB684 += D_FE_000FB685;
        D_FE_000FB670 += D_FE_000FB678 * move[D_FE_000FB66C];
        D_FE_000FB674 += D_FE_000FB678 * move[D_FE_000FB66C + 1];
        D_FE_000FB680 += D_FE_000FB67C * turn[D_FE_000FB66C >> 1];
        HUD_DrawIcon__FUissUsUsffUiUiUiUif(D_FE_001444C0, 200, 200, 64, 64, D_FE_000FB670, D_FE_000FB674,
                                           (D_FE_000FB684 << 24) | 0x00FFFFFF, D_FE_000FB684 | 0x80FFFF00,
                                           (D_FE_000FB684 << 16) | 0xFF000000,
                                           (D_FE_000FB684 << 8) | 0x800000FF, D_FE_000FB680);
    }
}

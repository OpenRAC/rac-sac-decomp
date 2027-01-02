/* func_L01_182BD8 -- 416 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of a turning object: integrates a vector, fires
 * callbacks, and advances an angle.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_05CA70.c.
 */

typedef struct G {
    char pad_00[0x3B8];
    int w3B8;
    char pad_3BC[0x1BC];
    float v578[3];
    char pad_584[0x14];
    float v598[3];
    char pad_5A4[0x4];
    float v5A8[3];
    char pad_5B4[0xD8];
    float v68C[3];
    float t698;
    char pad_69C[0x10];
    unsigned int flags6AC;
    char pad_6B0[0x18];
    float f6C8;
    char pad_6CC[0xC];
    float f6D8;
    char pad_6DC[0x18];
    float f6F4;
    float f6F8;
    char pad_6FC[0x4C];
    float f748;
    float f74C;
} G;

extern char g_zeroVec3[];
extern char D_L01_002B89A8[];
extern char D_L01_00182EF8[];
extern void func_L01_181A50(G *g, float *v, float a, float b);
extern void func_L01_182140(G *g, int b, char *tab);
extern void func_L01_1820C0(G *g, int a);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, char *fn, void *context);
extern void PLAYER_LookAt__FP6PLAYERPC4VEC3(G *g, float *v);

void func_L01_182BD8(G *g, int b)
{
    float t;
    float *pa;
    float *pb;
    float *pc;
    float c;

    func_L01_181A50(g, g->v578, g->f6C8, g->f6D8);
    t = g->t698;
    pa = g->v598;
    pb = g->v68C;
    pc = g->v5A8;
    pc[0] = pb[0] + pa[0] * t;
    pc[1] = pb[1] + pa[1] * t;
    pc[2] = pb[2] + pa[2] * t;
    if ((g->flags6AC >> 1) & 1) {
        if (b) {
            func_L01_182140(g, b, g_zeroVec3);
            if (g->w3B8) {
                func_L01_182140(g, g->w3B8, D_L01_002B89A8);
            }
            DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(0x1A, D_L01_00182EF8, g);
        }
    }
    c = g->f74C;
    g->f6F8 = g->f6F8 - (1.0f / (0.6f * 25.0f));
    g->f748 = c * c * c;
    g->f74C = c - (1.25f * (1.0f / 25.0f));
    if (g->f6F8 > 0.0f) {
        g->f6F4 = -3.1415927f;
    } else {
        g->f6F4 = g->f6F4 + 3.1415927f * (1.0f / 25.0f);
        if (g->f6F4 > 3.1415927f) {
            g->f6F4 = g->f6F4 - 6.2831855f;
        }
    }
    func_L01_1820C0(g, ((g->flags6AC >> 4) & 1) ^ 1);
    PLAYER_LookAt__FP6PLAYERPC4VEC3(g, (float *)((char *)g + 0x60));
}

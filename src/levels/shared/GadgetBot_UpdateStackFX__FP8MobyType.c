/* GadgetBot_UpdateStackFX__FP8MobyType -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the bots stand in a stack, moves the glow up and down and gives off a distortion
 * wave of that color at each bot, every eighth frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct BotStack {
    Moby *bots[3];                  /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    float glow;                     /* 0x18 */
    char pad_1C[4];
    unsigned char count;            /* 0x20 */
    unsigned char mode;             /* 0x21 */
    unsigned char glowRising;       /* 0x22 */
} BotStack;

typedef struct DistortWaveConfig DistortWaveConfig;

extern BotStack D_L04_003D26B0;
extern DistortWaveConfig D_L04_00289A88;
extern int D_L04_00289A2C;
extern unsigned int g_frameCount;

extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void DistortWave_Emit__FPC4VEC3PC17DistortWaveConfigUiUiiP4VEC3(const VEC3 *pos,
    const DistortWaveConfig *config, unsigned int startColor, unsigned int endColor, int material, VEC3 *anchor);

void GadgetBot_UpdateStackFX__FP8MobyType(struct MobyType *type)
{
    unsigned int color;
    unsigned int endColor;          /* the same color, faded out */
    unsigned int i;

    if (D_L04_003D26B0.mode == 2 && (g_frameCount & 7) == 0) {
        if (D_L04_003D26B0.glowRising) {
            D_L04_003D26B0.glow += 0.125f;
            if (D_L04_003D26B0.glow >= 1.0f) {
                D_L04_003D26B0.glow = 1.0f;
                D_L04_003D26B0.glowRising = 0;
            }
        } else {
            D_L04_003D26B0.glow -= 0.125f;
            if (D_L04_003D26B0.glow <= 0.0f) {
                D_L04_003D26B0.glow = 0.0f;
                D_L04_003D26B0.glowRising = 1;
            }
        }
        color = MU_LerpColor__FUiUif(0xFFFF66FF, 0xFFFF6666, D_L04_003D26B0.glow);
        endColor = color & 0xFFFFFF;
        for (i = 0; i < D_L04_003D26B0.count; i++) {
            DistortWave_Emit__FPC4VEC3PC17DistortWaveConfigUiUiiP4VEC3(&D_L04_003D26B0.bots[i]->pos,
                &D_L04_00289A88, color, endColor, D_L04_00289A2C, &D_L04_003D26B0.bots[i]->pos);
        }
    }
}

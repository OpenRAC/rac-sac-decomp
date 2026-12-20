/* ElectroshockWave_InitType__FP8MobyType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a table of sine/cosine pairs over one turn, registers the
 * electroshock ribbon linear system and keeps its handle in a global.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16C558.c.
 */

typedef struct SinCos {
    float s;
    float c;
} SinCos;

extern SinCos D_L03_003DD330[];
extern char g_ParticleTextureHandles[];
extern int D_L03_002955E0;
extern float sinf(float x);
extern float cosf(float x);
extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zWrite, int colorKey, int alphaKey, int bloom, int blend);

void ElectroshockWave_InitType__FP8MobyType(void *unused)
{
    SinCos *p = D_L03_003DD330;
    float angle = 0.0f;
    float step = 0.31415927f;
    unsigned int i = 0;
    char *handles;

    do {
        i++;
        p->s = sinf(angle);
        p->c = cosf(angle);
        angle += step;
        p++;
    } while (i < 21);
    handles = g_ParticleTextureHandles;
    D_L03_002955E0 = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(11, *(int *)(handles + 0x118), 0, 0, 1, 1, 1);
}

/* GCS_WaveBomberGrid_RefreshWave__FP4MobyP14GCS_WaveConfig -- 816 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fills a controller record and its two sub-records from a template record.
 * Each value or triple is copied with a scale factor; when a template entry
 * is unset, the current record value is written back to the template instead.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_137EA8.c.
 */

extern void GCS_WaveBomberGrid_Overridevalue__FP4VEC3T0f(char *a0, char *a1, float w);
extern void GCS_WaveBomberGrid_Overridevalue__FPfT0f(float *a0, float *a1, float k);
extern void GCS_WaveBomberGrid_Overridevalue__FPiT0(int *first, int *second);
extern void GCSBOMBER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSBOMBER_Config(int a0, char *s0);
extern int GLOBALVARS_IsInReplayMode__Fv(void);

void GCS_WaveBomberGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(char *a, char *b)
{
    char *g;
    char *h;
    char *t;
    int *p;
    char *rec;
    char *t28;
    unsigned char ok;

    g = *(char **)(b + 0x28);
    h = *(char **)(b + 0x2C);
    t = *(char **)(a + 0x54);
    p = *(int **)(b + 4);
    rec = *(char **)g;
    *(int *)h = 0;
    GCS_WaveBomberGrid_Overridevalue__FP4VEC3T0f(b + 0x14, t + 0x1C, 1.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(b + 0x24), (float *)(t + 0xC), 25.0f);
    t28 = t + 0x28;
    GCS_WaveBomberGrid_Overridevalue__FP4VEC3T0f(b + 0x34, t28, -1.0f);
    GCS_WaveBomberGrid_Overridevalue__FP4VEC3T0f(b + 0x54, t28, 1.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(b + 0x60), (float *)(t + 0x18), 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(b + 0x64), (float *)(t + 0x10), 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(b + 0x70), (float *)(t + 0x3C), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(b + 0x74), (float *)(t + 0x40), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(b + 0x78), (float *)(t + 0x44), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FP4VEC3T0f(b + 0x7C, t + 0x48, 1.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(b + 0x90), (float *)(t + 0x14), 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPiT0(p, (int *)(t + 0x34));
    GCS_WaveBomberGrid_Overridevalue__FPiT0(p + 1, (int *)(t + 0x38));
    ok = GLOBALVARS_IsInReplayMode__Fv();
    if (ok) {
        p[0] = p[0] * 3 / 2;
        p[1] = p[1] * 3 / 2;
        *(float *)(b + 0x90) = *(float *)(b + 0x90) / 1.5f;
    }
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(rec + 4), (float *)(t + 0x60), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(rec + 8), (float *)(t + 0x64), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(rec + 0xC), (float *)(t + 0x68), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FP4VEC3T0f(rec + 0x10, t + 0x54, 1.0f);
    GCS_WaveBomberGrid_Overridevalue__FPiT0((int *)(h + 8), (int *)(t + 8));
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 4), (float *)(t + 4), 1.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0xC), (float *)(t + 0x6C), 1.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x10), (float *)(t + 0x70), 1.0f / 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x14), (float *)(t + 0x74), 1.0f / 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x18), (float *)(t + 0x78), (1.0f / 25.0f) * (1.0f / 25.0f));
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x1C), (float *)(t + 0x7C), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x20), (float *)(t + 0x80), 0.01745329238474369f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x34), (float *)(t + 0x84), 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x38), (float *)(t + 0x88), 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x3C), (float *)(t + 0x8C), 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x40), (float *)(t + 0x90), 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FP4VEC3T0f(h + 0x44, t + 0x94, 1.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x50), (float *)(t + 0xA0), 1.0f / 25.0f);
    GCS_WaveBomberGrid_Overridevalue__FPfT0f((float *)(h + 0x54), (float *)(t + 0xA4), (1.0f / 25.0f) * (1.0f / 25.0f));
    GCSBOMBER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSBOMBER_Config((int)g, h);
}

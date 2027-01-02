/* Update__17GCSHIP_DeathState -- 340 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the death-state timer, requests a level restart at the end, drives
 * the screen fade over the middle of the timer range and clears the ship's
 * transition state.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1379D8.c.
 */
struct DeathStateObj {
    char pad0[4];
    float t;
};

struct GcshipState {
    char pad0[0x138];
    int w138;
    char pad13C[0x24];
    unsigned char b160;
    char pad161[3];
    int w164;
};

extern struct GcshipState g_gcship;

extern void LEVEL_RequestRestart__Fv(void);
extern void FADEOVERLAY_SetColor__FUiUcUc(unsigned int, unsigned char, unsigned char);
extern void GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(float);
extern void GCSHIP_AnimBlendActive__F10GCS_AnimIDff(int, float, float);

static __inline__ float *MinP(float *a, float *b) { return (*a < *b) ? a : b; }

int Update__17GCSHIP_DeathState(struct DeathStateObj *self)
{
    float m;
    float one;
    float k;

    self->t += 1.0f;
    if (self->t >= 1.9f * 25.0f) {
        LEVEL_RequestRestart__Fv();
    }
    if (self->t > 25.0f) {
        one = 1.0f;
        m = (self->t - 25.0f) * (1.0f / (0.8333333f * 25.0f));
        k = *MinP(&m, &one);
        FADEOVERLAY_SetColor__FUiUcUc((unsigned int)((int)(k * 255.89999389648438f) << 24), 0x20, 2);
        GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(1.0f - k);
    }
    if (self->t <= 11.0f && self->t > 10.0f) {
        GCSHIP_AnimBlendActive__F10GCS_AnimIDff(0, 0.0f, 0.15000000596046448f);
    }
    g_gcship.w164 = -1;
    g_gcship.b160 = 0;
    g_gcship.w138 = 0;
    return -1;
}

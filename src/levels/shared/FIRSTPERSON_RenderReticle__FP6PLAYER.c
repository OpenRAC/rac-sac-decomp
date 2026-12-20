/* FIRSTPERSON_RenderReticle__FP6PLAYER -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the first-person reticle quad: a pulsing texture whose colour blends
 * toward a fixed colour as the timer runs, with the fade as alpha.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_06ABB8.c.
 */

typedef struct PLAYER {
    char pad_000[0x6F0];
    float fade_6F0;          /* 0x6F0 */
    float phase_6F4;         /* 0x6F4 */
    float timer_6F8;         /* 0x6F8 */
    unsigned char hidden_6FC; /* 0x6FC */
} PLAYER;

struct AglTexture;

extern float sinf(float x);
extern struct AglTexture *GetTextureIDUseTxtName__14DrawObjManagerUi(unsigned int name);
extern void HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(struct AglTexture *texture, short x, short y,
                                                                  unsigned short w, unsigned short h,
                                                                  unsigned short u0, unsigned short v0,
                                                                  unsigned short u1, unsigned short v1,
                                                                  unsigned int color);

static __inline__ float lerpf(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float *maxRef(float *a, float *b)
{
    return (*a < *b) ? b : a;
}

void FIRSTPERSON_RenderReticle__FP6PLAYER(PLAYER *self)
{
    float zero;
    float t;
    float sq;
    float s;
    float c0, c1, c2;
    int ia, ir, ig, ib;
    unsigned int col;
    struct AglTexture *tex;

    if (self->fade_6F0 <= 0.0f) {
        return;
    }
    if (self->hidden_6FC) {
        return;
    }
    zero = 0.0f;
    t = *maxRef(&self->timer_6F8, &zero);
    sq = t * t;
    s = sinf(self->phase_6F4) * 0.5f + 0.5f;
    c0 = s * 0.5f + 0.5f;
    c1 = s * -1.0f + 1.0f;
    c2 = s * 0.0f + 1.0f;
    ir = (int)(lerpf(c1, 0.0f, sq) * 255.9f);
    ig = (int)(lerpf(c2, 0.0f, sq) * 255.9f);
    ib = (int)(lerpf(c1, 1.0f, sq) * 255.9f);
    ia = (int)(lerpf(c0, 1.0f, sq) * 255.9f * self->fade_6F0);
    col = ia << 24;
    col |= ir << 16;
    col |= ig << 8;
    col |= ib;
    tex = GetTextureIDUseTxtName__14DrawObjManagerUi(0x9357CBD3);
    HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(tex, 0xF0, 0x88, 0x10, 0x10, 0, 0, 0x10, 0x10, col);
}

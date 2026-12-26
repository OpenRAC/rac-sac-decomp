/* TimedButtonController_DrawBeatLines__Fff -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the beat lines of a timed button: a run of small textured bars
 * spaced 68 units apart, starting from the fractional part of the phase.
 */

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[4];
    int id;                                 /* 0x14 */
    char pad_18[0x18];
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

/* Bias of the phase, in beats. */
#define PHASE_BIAS (-0.03f)

extern AglTexture *GetParticelTextureID__14DrawObjManagerUi(unsigned int id);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern float modff(float x, float *iptr);

void TimedButtonController_DrawBeatLines__Fff(float phase, float unused)
{
    unsigned int pos = 0;
    unsigned int count = 7;
    unsigned int drawn = 0;
    unsigned short height;
    unsigned int width;
    float ipart = 0;
    float offset = (modff(phase, &ipart) - PHASE_BIAS) * 68.0f;
    width = GetParticelTextureID__14DrawObjManagerUi(0x11F)->width;
    height = GetParticelTextureID__14DrawObjManagerUi(0x11F)->height;

    while (drawn < count) {
        int y = (int)((float)pos + offset + 2.0f);
        drawn++;
        pos += 68;
        if (y < 0) {
            count++;
        } else {
            AglTexture *tex = GetParticelTextureID__14DrawObjManagerUi(0x11F);
            float fy = (float)y;
            short x0 = (short)(int)(fy - 2.0f);
            short x1 = (short)(int)(fy + 2.0f);
            HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(tex, x0, 0x10B, x1, 0xC9, 0, 0, width, height, 0x66999999);
        }
    }
}

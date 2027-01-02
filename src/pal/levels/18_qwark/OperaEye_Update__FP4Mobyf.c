/* OperaEye_Update__FP4Mobyf -- 476 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens and closes an eye of the opera: while idle it waits for its timer, plays a
 * sound, opens, closes again and picks a new random delay; in its other mode it
 * only opens slowly.
 */

typedef struct EyeState {
    float delay;                    /* 0x00 */
} EyeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    EyeState *state;                /* 0x58 */
    char pad_5C[0x14];
    float open;                     /* 0x70 */
} Moby;

typedef struct FloatRange {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} FloatRange;

struct DRAW_RenderContext;

extern FloatRange D_L18_0024CCA8;
extern int rand(void);
extern void OperaEye_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context,
                                                     void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const struct DRAW_RenderContext *, void *), void *data, unsigned int order);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const void *pos, float volume,
                                                         float pitch, int flag, float f2, float f3,
                                                         float f4);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656612873e-10f);
}

void OperaEye_Update__FP4Mobyf(Moby *self, float dt)
{
    EyeState *state;

    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
        OperaEye_Draw__FPC18DRAW_RenderContextPv, self, 0);
    state = self->state;
    if (self->mode == 1) {
        if (self->phase == 0) {
            self->open += 0.8f / 25.0f;
            if (self->open >= 1.0f) {
                self->open = 1.0f;
                self->phase = 1;
            }
        }
    } else if (self->mode == 0) {
        if (self->phase == 0) {
            state->delay -= 1.0f / 25.0f;
            if (state->delay <= 0.0f) {
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xCF36467B, 0, 1.0f, 1.0f,
                                                              1, 1.0f, 1.0f, 1.0f);
                self->open = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            self->open += 1.0f / (0.1f * 25.0f);
            if (self->open >= 1.0f) {
                self->open = 1.0f;
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            self->open -= 1.0f / (0.1f * 25.0f);
            if (self->open <= 0.0f) {
                state->delay = RandomRange(D_L18_0024CCA8.min, D_L18_0024CCA8.max);
                self->phase = 0;
            }
        }
    }
}

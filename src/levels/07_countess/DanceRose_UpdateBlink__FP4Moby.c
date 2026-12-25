/* DanceRose_UpdateBlink__FP4Moby -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blinks a red light on the rose until it explodes: a card that fades out over
 * sixteen frames, with a beep at the start of each period.
 * The test of the frame against sixteen is always true, as in the retail code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct RoseState {
    char pad_00[0x49];
    unsigned char exploded;         /* 0x49 */
} RoseState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    RoseState *state;               /* 0x58 */
} Moby;

extern unsigned int g_frameCount;
extern int D_L07_00311E8C;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, int a, float b, int c);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ int LerpInt(int from, int to, float t)
{
    return from + (int)(t * (to - from));
}

void DanceRose_UpdateBlink__FP4Moby(Moby *self)
{
    if (!self->state->exploded) {
        unsigned int frame = g_frameCount & 0xF;

        if (frame < 16) {
            unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x1D, D_L07_00311E8C, 0, 0, 1, 1, 0, 3, 0, 0);
            int alpha = LerpInt(0xFF, 0, frame / 15.0f);

            DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&self->pos, material, 0.25f, 0.25f, (alpha << 24) | 0xFF, 0xFFFF, 0.1f, 0);
        }
        if (frame == 0) {
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x92DA6FAF, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
    }
}

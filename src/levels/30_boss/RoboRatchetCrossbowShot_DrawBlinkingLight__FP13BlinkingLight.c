/* RoboRatchetCrossbowShot_DrawBlinkingLight__FP13BlinkingLight -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a light that rises, holds, falls and pauses, each cycle at a new
 * rate, with a sound at the peak. While it is lit, it adds a point light and
 * draws a large and a small glow at a fixed point of the dart.
 * The retail code masks the alpha byte again after shifting it down; this is kept.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_164788.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Moby Moby;

typedef struct {
    unsigned int id;
} SoundHandle;

typedef struct {
    Moby *moby_00;
    unsigned int color_04;
    float rise_08;
    float fall_0C;
    float level_10;
    float peak_14;
    float hold_18;
    float pause_1C;
    float rate_20;
    float timer_24;
    unsigned int state_28;
    float size_2C;
} BlinkingLight;

extern int g_crossbowDart_glowMaterial;
extern int g_crossbowDart_glowMaterial2;
extern const Vec3 D_L30_002998D0;
extern SoundHandle D_L30_0039E5D8;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, const Moby *matrix, const Vec3 *v);
extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(const Vec3 *pos, unsigned int color, float intensity);
extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const Vec3 *pos, unsigned int material, float width, float height, unsigned int color, int a, float angle, int b);

void RoboRatchetCrossbowShot_DrawBlinkingLight__FP13BlinkingLight(BlinkingLight *self)
{
    Vec3 pos;
    unsigned int color;
    float inv;

    switch (self->state_28) {
    case 0:
        self->level_10 = self->level_10 + self->rise_08;
        if (self->peak_14 <= self->level_10) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self->moby_00, &D_L30_0039E5D8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->state_28 = 1;
            self->level_10 = self->peak_14;
            self->timer_24 = 0;
        }
        break;
    case 1:
        self->timer_24 = self->timer_24 + 1.0f;
        if (self->hold_18 <= self->timer_24) {
            self->timer_24 = 0;
            self->state_28 = 2;
        }
        break;
    case 2:
        self->level_10 = self->level_10 - self->fall_0C;
        if (self->level_10 <= 0.0f) {
            self->state_28 = 3;
            self->level_10 = 0.0f;
            self->timer_24 = 0;
        }
        break;
    case 3:
        self->timer_24 = self->timer_24 + 1.0f;
        if (self->pause_1C <= self->timer_24) {
            inv = 1.0f / self->rate_20;
            self->rise_08 = self->rise_08 * self->rate_20;
            self->fall_0C = self->fall_0C * self->rate_20;
            self->pause_1C = self->pause_1C * inv;
            self->hold_18 = self->hold_18 * inv;
            self->state_28 = 0;
            self->timer_24 = 0;
        }
        break;
    }
    if (0.01f < self->level_10) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, self->moby_00, &D_L30_002998D0);
        LIGHT_DynamicPointLight__FPC4VEC3Uif(&pos, self->color_04, self->level_10);
        color = (self->color_04 & 0xFFFFFF) | ((unsigned int)(int)((float)((self->color_04 >> 24) & 0xFF) * self->level_10 / self->peak_14) << 24);
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, g_crossbowDart_glowMaterial, self->size_2C, self->size_2C, color, 0, 0.0f, 0);
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, g_crossbowDart_glowMaterial2, self->size_2C * 0.5f, self->size_2C * 0.5f, color, 0, 0.0f, 0);
    }
}

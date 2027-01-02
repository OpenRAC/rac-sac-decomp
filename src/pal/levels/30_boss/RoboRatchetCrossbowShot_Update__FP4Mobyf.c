/* RoboRatchetCrossbowShot_Update__FP4Mobyf -- 688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a crossbow shot: blinks until the fuse ends, grows the blast sphere, fades it
 * and removes the shot once its sound is over, while the trail lines fade out. The number of
 * growth frames is interpolated between two equal values, as in the retail.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00; /* 0x00 */
    unsigned int word_04; /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SoundSphereCallbackData {
    VEC3 pos; /* 0x00 */
    float radius; /* 0x0C */
} SoundSphereCallbackData;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct BlinkingLight {
    char pad_00[0x54];
} BlinkingLight;

typedef struct CrossbowShotState {
    SoundSphereCallbackData sphere; /* 0x000 */
    char pad_010[0x6C];
    Line_Group lines[2]; /* 0x07C */
    BlinkingLight light; /* 0x13C */
    float alpha; /* 0x190 */
    unsigned char linesActive; /* 0x194 */
    unsigned char field_195; /* 0x195 */
    char pad_196[0x2];
    float growFrames; /* 0x198 */
    unsigned int sound; /* 0x19C */
} CrossbowShotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    CrossbowShotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L30_0039E5E0;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void SOUND_SphereSetupCallback__FUiP23SoundSphereCallbackData(unsigned int handle, SoundSphereCallbackData *data);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void RoboRatchetCrossbowShot_DrawBlinkingLight__FP13BlinkingLight(BlinkingLight *light);
extern void RoboRatchetCrossbowShot_DrawStaticSphereEffect__FP4Mobyf(Moby *self, float alpha);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern unsigned int Line_GetColor__FP10Line_Group(Line_Group *lines);
extern void Line_SetColor__FP10Line_GroupUi(Line_Group *lines, unsigned int color);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

void RoboRatchetCrossbowShot_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    CrossbowShotState *state = self->state;

    switch (self->mode) {
    case 0:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = 1;
            state->sphere.radius = 0.0f;
            Copy(&state->sphere.pos, &self->pos);
            state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L30_0039E5E0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            SOUND_SphereSetupCallback__FUiP23SoundSphereCallbackData(state->sound, &state->sphere);
            self->flags |= 0x20;
        } else {
            RoboRatchetCrossbowShot_DrawBlinkingLight__FP13BlinkingLight(&state->light);
        }
        break;

    case 1:
        state->sphere.radius += 18.0f / state->growFrames;
        RoboRatchetCrossbowShot_DrawStaticSphereEffect__FP4Mobyf(self, 1.0f);
        if (state->sphere.radius >= 18.0f) {
            self->mode = 2;
            state->alpha = 1.0f;
        }
        state->growFrames = Lerp(100.0f, 100.0f, state->sphere.radius / 18.0f);
        break;

    case 2:
        state->alpha -= 1.0f / (0.2f * 25.0f);
        state->sphere.radius += 18.0f / 100.0f;
        if (state->alpha <= 0.5f) {
            state->field_195 = 0;
            if (state->alpha <= 0.0f) {
                self->mode = 3;
                break;
            }
        }
        RoboRatchetCrossbowShot_DrawStaticSphereEffect__FP4Mobyf(self, state->alpha);
        break;

    case 3:
        if (SOUND_IsDone__FUi(state->sound) || !SOUND_IsHandleValid__FUi(state->sound)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        break;
    }

    if (state->linesActive) {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            int alpha = (Line_GetColor__FP10Line_Group(&state->lines[i]) >> 24) - 30;

            if (alpha <= 0) {
                Line_Stop__FP10Line_Group(&state->lines[i]);
                state->linesActive = 0;
            } else {
                Line_SetColor__FP10Line_GroupUi(&state->lines[i], (alpha << 24) | 0xFF2254);
            }
        }
    }
}

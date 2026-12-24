/* ShardGun_StartFire__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a shot of the shard gun: sets the range of the current upgrade level,
 * arms the release timer, stops the looping sound and plays the fire animation.
 */

typedef struct ShardGunState {
    char pad_00[0xC];
    float releaseTime;  /* 0x0C */
    unsigned int sound; /* 0x10 */
} ShardGunState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    ShardGunState *state; /* 0x58 */
    char pad_5C[0x14];
    float field_70; /* 0x70 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level; /* 0x5C */
} GadgetData;

typedef struct SoundHandle {
    unsigned int value;
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern float D_L03_002D8170[];

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);

void ShardGun_StartFire__FP4Moby(Moby *self)
{
    ShardGunState *state = self->state;

    self->field_70 = D_L03_002D8170[GADGET_GetData__FUi(3)->level] * 2.0f;
    state->releaseTime = 0.02f;
    if (state->sound != G_invalidSoundHandle.value) {
        MOBY_StopSound__FUi(state->sound);
        state->sound = G_invalidSoundHandle.value;
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
    self->mode = 8;
}

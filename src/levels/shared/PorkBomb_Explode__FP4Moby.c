/* PorkBomb_Explode__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the explosion that belongs to the level of the bomb, plays its sounds
 * and puts the bomb into its exploded mode.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct PorkBombState {
    char pad_00[0x50];
    unsigned int level;         /* 0x50 */
} PorkBombState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    PorkBombState *state;       /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    int timer;                  /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern SOUND_ASSET_HANDLE D_L03_003DA768;
extern SOUND_ASSET_HANDLE D_L03_003DA770;
extern SOUND_ASSET_HANDLE D_L03_003DA778;

extern void KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3T1f(int id, const VEC3 *pos, const VEC3 *up, float time);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char channel, int extra);

void PorkBomb_Explode__FP4Moby(Moby *self)
{
    PorkBombState *state = self->state;

    if (state->level > 2) {
        KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3T1f(4, &self->pos, &G_UpVector, 0.0f);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA770, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    } else {
        KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3T1f(state->level, &self->pos, &G_UpVector, 0.0f);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA768, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA778, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    self->mode = 2;
    self->timer = 0;
    self->flags |= 0x20;
}

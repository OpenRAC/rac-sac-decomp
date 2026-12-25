/* WindWall_Init__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the eight layers of the wind wall, its size and its fade, and starts
 * its sound with a sound sphere at the wall's position. Returns 1.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WindWallLayer {
    VEC2 angle;                     /* 0x00 */
    VEC2 spin;                      /* 0x08 */
} WindWallLayer;

typedef struct WindWallLayerConfig {
    char pad_00[0x30];
    float spinSpeed;                /* 0x30 */
} WindWallLayerConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct SoundSphereCallbackData {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
} SoundSphereCallbackData;

typedef struct WindWallState {
    WindWallLayer layers[8];        /* 0x00 */
    float height;                   /* 0x80 */
    SoundSphereCallbackData sphere; /* 0x84 */
    float field_94;                 /* 0x94 */
    float fade;                     /* 0x98 */
    unsigned char field_9C;         /* 0x9C */
    unsigned int sound;             /* 0xA0 */
} WindWallState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    WindWallState *state;           /* 0x58 */
} Moby;

extern const WindWallLayerConfig D_L30_0039E6F8[8];
extern const SOUND_ASSET_HANDLE D_L30_0039DB50;

extern void WindWall_InitLayer__FP13WindWallLayerPC19WindWallLayerConfig(WindWallLayer *layer, const WindWallLayerConfig *config);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void SOUND_SphereSetupCallback__FUiP23SoundSphereCallbackData(unsigned int sound, SoundSphereCallbackData *data);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int WindWall_Init__FP4Moby(Moby *moby)
{
    WindWallState *state = moby->state;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        WindWall_InitLayer__FP13WindWallLayerPC19WindWallLayerConfig(&state->layers[i], &D_L30_0039E6F8[i]);
    }
    state->field_9C = 0;
    state->sphere.radius = 0.1f;
    state->height = 0.1f;
    state->field_94 = 0.0f;
    state->fade = 0.0f;
    Copy(&state->sphere.pos, &moby->pos);
    state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L30_0039DB50, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    SOUND_SphereSetupCallback__FUiP23SoundSphereCallbackData(state->sound, &state->sphere);
    moby->mode = 0;
    return 1;
}

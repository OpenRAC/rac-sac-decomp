/* ThermOpticGlasses_InitDecode__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the sixteen bars of the decoding display random levels, raises one of
 * them to the top and plays the decoding sound.
 */

typedef struct SOUND_ASSET_HANDLE { int bank, sound; } SOUND_ASSET_HANDLE;

typedef struct GlassesState {
    char pad_00[0x68];
    float level[4][4];                      /* 0x68 */
} GlassesState;

typedef struct Moby {
    char pad_00[0x58];
    GlassesState *vars;                     /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE D_L01_003B0DB8;
extern int rand(void);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, unsigned char b);

static __inline__ float RandomFloat(float low, float high)
{
    return low + (high - low) * (rand() * (1.0f / 2147483648.0f));
}

/* A random number below limit. */
static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

void ThermOpticGlasses_InitDecode__FP4Moby(Moby *moby)
{
    GlassesState *state = moby->vars;
    unsigned int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            state->level[i][j] = RandomFloat(5.0f, 23.0f);
        }
    }
    state->level[RandomBelow(4)][RandomBelow(4)] = 23.0f;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003B0DB8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

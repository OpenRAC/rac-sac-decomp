/* ThermOpticGlasses_Init__FP4Moby -- 768 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the state of the glasses, puts them in the player's view, lays out the
 * two text windows and picks the random numbers and lines of the display.
 */

typedef struct { float x, y, z; } VEC3;
struct PLAYER;

typedef struct tFontPrintWindowData {
    int left, top, right, bottom;           /* 0x00 */
    short marginX, marginY;                 /* 0x10 */
    const char *text;                       /* 0x14 */
    char pad_18[8];
    unsigned int flags;                     /* 0x20 */
    char pad_24[0x15];
    unsigned char scrolling;                /* 0x39 */
} tFontPrintWindowData;

typedef struct GlassesState {
    struct PLAYER *player;                  /* 0x00 */
    struct Moby *target;                    /* 0x04 */
    float fov;                              /* 0x08 */
    float startFov;                         /* 0x0C */
    float shutter;                          /* 0x10 */
    int shutterOn;                          /* 0x14 */
    float shades;                           /* 0x18 */
    int field_1C;                           /* 0x1C */
    unsigned char frameSound;               /* 0x20 */
    unsigned char lockSound;                /* 0x21 */
    char pad_22[2];
    int sound_24;                           /* 0x24 */
    int sound_28;                           /* 0x28 */
    unsigned char field_2C;                 /* 0x2C */
    unsigned char newPicture;               /* 0x2D */
    char pad_2E[2];
    int numbers[10];                        /* 0x30 */
    int lines[3];                           /* 0x58 */
    unsigned int startFrame;                /* 0x64 */
} GlassesState;

typedef struct Moby {
    char pad_00[0x58];
    GlassesState *vars;                     /* 0x58 */
} Moby;

extern struct PLAYER *g_pActivePlayer;
typedef struct FrameCounter { unsigned int value; } FrameCounter;
typedef struct SoundHandle { int value; } SoundHandle;

extern FrameCounter g_frameCount;
extern SoundHandle G_invalidSoundHandle;
extern const VEC3 D_L01_002ADEC0;
extern const VEC3 D_L01_002ADEB0;
extern tFontPrintWindowData D_L01_003B2920;
extern tFontPrintWindowData D_L01_003B2978;
extern int rand(void);
extern float CAMERA_GetFov__Fv(void);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(struct PLAYER *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short centerX, short centerY, short width, short height, unsigned int color);
extern void ThermOpticGlasses_InitDecode__FP4Moby(Moby *moby);

/* A random number below limit. */
static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

/* The top of one of the three bands the screen is divided into. */
static __inline__ int BandTop(float band)
{
    return (int)(band / 3.0f * 272.0f);
}

int ThermOpticGlasses_Init__FP4Moby(Moby *moby)
{
    GlassesState *state = moby->vars;

    state->player = g_pActivePlayer;
    state->startFov = CAMERA_GetFov__Fv();
    state->fov = CAMERA_GetFov__Fv();
    state->shutter = 0.0f;
    state->shutterOn = 0;
    state->shades = 0.0f;
    state->field_1C = 0;
    state->frameSound = 0;
    state->lockSound = 0;
    state->field_2C = 0;
    state->newPicture = 0;
    state->startFrame = g_frameCount.value;
    state->target = 0;
    state->sound_24 = G_invalidSoundHandle.value;
    state->sound_28 = G_invalidSoundHandle.value;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(state->player, &D_L01_002ADEC0, &D_L01_002ADEB0, 0.6f, 0.4f, 20.0f, 0);

    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003B2920, 308, 144, 176, 205, 0x40602020);
    D_L01_003B2920.top += 31;
    D_L01_003B2920.bottom -= 9;
    D_L01_003B2920.flags |= 0x840;
    D_L01_003B2920.marginX = 5;
    D_L01_003B2920.marginY = 5;
    D_L01_003B2920.scrolling = 0;

    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003B2978, 308, 39, 176, 75, 0x40602020);
    D_L01_003B2978.top += 31;
    D_L01_003B2978.bottom -= 9;
    D_L01_003B2978.marginX = 5;
    D_L01_003B2978.marginY = 5;
    D_L01_003B2978.flags |= 0x4F;
    D_L01_003B2978.scrolling = 0;

    {
        unsigned int i;

        for (i = 0; i < 10; i++) {
            state->numbers[i] = RandomBelow(8000);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            int start = BandTop(i);
            int end = BandTop(i + 1);

            state->lines[i] = start + RandomBelow(end - start);
        }
    }
    ThermOpticGlasses_InitDecode__FP4Moby(moby);
    return 1;
}

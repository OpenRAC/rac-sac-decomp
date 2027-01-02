/* VID_MovieRequest__FUiUibPFPv_vPviT2 -- 440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a movie of the given level: blackens the screen, opens the file in the
 * player's language and enters the movie game mode. When movies are off the completion
 * callback is called at once.
 * Only the first seven languages of the European release have movies of their own: every
 * other language plays the files of language 0.
 */

typedef struct { unsigned char c[4]; } APERGBA;

typedef union PlatformFlags {
    struct {
        unsigned long low : 32;
        unsigned char f32 : 1;
        unsigned char f33 : 1;
        unsigned char f34 : 1;
        unsigned char f35 : 1;
        unsigned char f36 : 1;
        unsigned char f37 : 1;
        unsigned char f38 : 1;
        unsigned char f39 : 1;
    } bits;
    unsigned long all;
} PlatformFlags;

typedef struct AglTarget {
    char pad_00[0x54];
    unsigned char clear;                    /* 0x54 */
    char pad_55[0x8B];
    struct AglView *view;                   /* 0xE0 */
    char pad_E4[0x14];
    unsigned char **hackFlag;               /* 0xF8 */
} AglTarget;

typedef struct AglView {
    char pad_00[0x10];
    APERGBA color;                          /* 0x10 */
} AglView;

typedef struct McpState {
    int w00;
    int command;                            /* 0x04 */
    char pad_08[0x30];
    PlatformFlags flags;                    /* 0x38 */
    char pad_40[0x1C094 - 0x40];
    AglTarget *mainTarget;                  /* 0x1C094 */
    AglTarget *hudTarget;                   /* 0x1C098 */
    void *level;                            /* 0x1C09C */
} McpState;

typedef struct McpStateRef { McpState *instance; } McpStateRef;
extern McpStateRef g_pMcpGlobals;

typedef struct AglMovie {
    char pad_000[0x108];
    float scaleX;                           /* 0x108 */
    float scaleY;                           /* 0x10C */
} AglMovie;

typedef struct GlobalVars {
    char pad_000[0x3C];
    unsigned int language;                  /* 0x3C */
} GlobalVars;

typedef struct MATRIX4 MATRIX4;
extern int D_L01_0025321C;
extern AglMovie *D_L01_00253220;

typedef struct MovieDone {
    void (*value)(void *);
} MovieDone;

extern MovieDone D_L01_00253224;

typedef struct MovieDoneData {
    void *value;
} MovieDoneData;

extern MovieDoneData D_L01_00253228;
extern unsigned char D_L01_00253238;
extern GlobalVars *pGV;
extern int G_levelId;
extern int gCurrentVideoLevel;
extern unsigned int gCurrentVideoId;
extern void Set__7ApeRGBAUcUcUcUc(APERGBA *color, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern const char *VID_GetMovieName__FUiUi(unsigned int level, unsigned int movie);
extern AglMovie *Open__8AglMoviePCcUi(const char *name, unsigned int language);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int argument);
extern void SOUND_PauseAll__Fb(unsigned char pause);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);

static __inline__ void SetMovieScale(AglMovie *movie, float scale)
{
    movie->scaleX = scale;
    movie->scaleY = scale;
}

/* The levels share their movie sets by groups of three. */
static __inline__ int GetVideoLevel(int level)
{
    if (level != 0) {
        return (level - 1) / 3 + 1;
    }
    return 0;
}

void VID_MovieRequest__FUiUibPFPv_vPviT2(unsigned int level, unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable)
{
    D_L01_00253238 = skippable;
    if (D_L01_0025321C) {
        APERGBA black;
        int language;

        Set__7ApeRGBAUcUcUcUc(&black, 0, 0, 0, 255);
        g_pMcpGlobals.instance->hudTarget->view->color = black;
        D_L01_00253224.value = done;
        D_L01_00253228.value = data;
        language = pGV->language;
        if (language >= 7) {
            language = 0;
        }
        if (G_levelId == 32) {
            language = 0;
        }
        D_L01_00253220 = Open__8AglMoviePCcUi(VID_GetMovieName__FUiUi(level, movie), language);
        if (D_L01_00253220 != 0) {
            if (G_levelId == 32) {
                SetMovieScale(D_L01_00253220, 1.0f);
            } else {
                SetMovieScale(D_L01_00253220, 2.0f);
            }
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(12, 0);
            SOUND_PauseAll__Fb(1);
            SOUND_Update__FPC7MATRIX4T0(0, 0);
            if (level == 31) {
                gCurrentVideoLevel = 15;
            } else {
                gCurrentVideoLevel = GetVideoLevel(level);
            }
            gCurrentVideoId = movie;
        }
    } else if (done != 0) {
        done(data);
    }
}

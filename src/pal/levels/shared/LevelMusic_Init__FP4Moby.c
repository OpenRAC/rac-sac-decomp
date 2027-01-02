/* LevelMusic_Init__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens the music stream named after the level and the track letter, or stops
 * the music that is playing when the level is only being restarted.
 */

typedef struct TriggerLink {
    int trigger;
} TriggerLink;

typedef struct LevelMusicProps {
    unsigned char track;   /* 0x00 */
    char pad_01[3];
    TriggerLink link;      /* 0x04 */
    char pad_08[8];
    int level;             /* 0x10 */
} LevelMusicProps;

typedef struct LevelMusicState {
    void *stream;          /* 0x00 */
    int file;              /* 0x04 */
    char pad_08[4];
    unsigned char failed;  /* 0x0C */
    unsigned char unk_0D;  /* 0x0D */
    unsigned char unk_0E;  /* 0x0E */
    unsigned char faded;   /* 0x0F */
} LevelMusicState;

typedef struct Moby {
    char pad_00[0x54];
    LevelMusicProps *props;   /* 0x54 */
    LevelMusicState *state;   /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern int G_levelId;
extern int D_L01_0026C2A0;
extern const char D_L01_002A8688[];

extern int sprintf(char *out, const char *format, ...);
extern int SNDSTREAM_Open__FPCc(const char *name);
extern void LevelMusic_StopCurrent__FUi(unsigned int slot);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

int LevelMusic_Init__FP4Moby(Moby *moby)
{
    LevelMusicState *state = moby->state;
    LevelMusicProps *props = moby->props;
    char name[256];
    unsigned int i;

    state->unk_0E = 0;
    state->unk_0D = 0;
    state->faded = 0;
    if (g_moby_firstInit) {
        state->failed = 0;
        if (props->level != 0) {
            sprintf(name, D_L01_002A8688, props->level == -1 ? G_levelId : props->level, (char)(props->track + 'A'));
            state->file = SNDSTREAM_Open__FPCc(name);
            state->stream = 0;
            if (state->file <= 0) {
                state->failed = 1;
                return 0;
            }
        } else {
            state->file = 0;
            state->stream = 0;
        }
    } else {
        for (i = 0; i < 2; i++) {
            LevelMusic_StopCurrent__FUi(i);
        }
    }
    D_L01_0026C2A0 = 25;
    MOBY_InitTriggerLink__FP11TriggerLink(&props->link);
    return 1;
}

/* NunBus_Release__FP4Moby -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the nun bus: remembers its heading, plays the release sound and,
 * unless a voice line is already playing, starts one of two thank-you lines.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct NunBusState {
    char pad_00[0x68];
    VEC3 heading;               /* 0x68 */
    char pad_74[0x4];
    unsigned int voice;         /* 0x78 */
} NunBusState;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;               /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    NunBusState *state;         /* 0x58 */
    char pad_5C[0x14];
    int target;                 /* 0x70 */
} Moby;

extern const char D_L23_00242D78[];
extern const char D_L23_00242D88[];

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int rand(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP(text, id)                                             \
    do {                                                                \
        HUDHELP_ForgetHelpWasShown__Fi(id);                             \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);       \
    } while (0)

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void NunBus_Release__FP4Moby(Moby *moby)
{
    NunBusState *state = moby->state;

    moby->mode = 1;
    moby->target = 0;
    CopyVec(&state->heading, &moby->forward);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xD254195C, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    if (!SOUND_IsHandleValid__FUi(state->voice)) {
        if (rand() & 1) {
            SHOW_HELP(D_L23_00242D78, -0x1DF);
        } else {
            SHOW_HELP(D_L23_00242D88, -0x1E0);
        }
        state->voice = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x964565AF, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
}

/* JackOfAllTrades_HandleDamageVO__FP4Moby -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Now and then plays a line of the boss when something hurts him. The line
 * depends on what kind of object did it, and each one is heard only once.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int nameHash;          /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
} Moby;

extern int rand(void);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

extern char D_L11_002C1B08[];
extern char D_L11_002C1B18[];
extern char D_L11_002C1B28[];
extern char D_L11_002C1B38[];

/* Shows the subtitle of a line, which also starts the voice. */
#define PLAY_LINE(text, id)                                             \
    do {                                                                \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0);        \
    } while (0)

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void JackOfAllTrades_HandleDamageVO__FP4Moby(Moby *self)
{
    int kind;

    if (LevelMusic_IsVOPlayingOrQueued__Fv())
        return;

    switch (self->type->nameHash) {
    default:
        kind = 3;
        break;
    case 0xEA8BDE84:
        kind = 0;
        break;
    case 0xA05EB178:
        kind = 1;
        break;
    case 0xF3AEA8BD:
        kind = 2;
        break;
    }

    if (LevelMusic_IsVOPlayingOrQueued__Fv())
        return;

    if (kind == 0 || kind == 2) {
        if (!HUDHELP_WasShown__Fi(-0x124) && RandomUnit() <= 0.1f) {
            PLAY_LINE(D_L11_002C1B08, -0x124);
            return;
        }
        if (!HUDHELP_WasShown__Fi(-0x127) && kind == 2 && RandomUnit() <= 0.1f) {
            PLAY_LINE(D_L11_002C1B18, -0x127);
            return;
        }
    } else if (!HUDHELP_WasShown__Fi(-0x126) && kind == 1 && RandomUnit() <= 0.05f) {
        PLAY_LINE(D_L11_002C1B28, -0x126);
        return;
    }

    if (!HUDHELP_WasShown__Fi(-0x125) && RandomUnit() <= 0.05f)
        PLAY_LINE(D_L11_002C1B38, -0x125);
}

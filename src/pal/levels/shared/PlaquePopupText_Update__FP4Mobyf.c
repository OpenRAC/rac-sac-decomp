/* PlaquePopupText_Update__FP4Mobyf -- 676 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a plaque the player can read: offers the prompt while the player is near, shows the text of the plaque when asked and hides it when the player leaves.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct PlaquePopupTextState {
    int helpId;                             /* 0x00 */
} PlaquePopupTextState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    PlaquePopupTextState *state;            /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int button, char *text, int a2, int a3, int a4);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern void HUDHELP_Hide__Fv(void);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

void PlaquePopupText_Update__FP4Mobyf(Moby *moby, float deltaTime)
{
    PlaquePopupTextState *state = moby->state;
    int isNear = DistanceSquared(&moby->pos, &g_pActivePlayer->pos) <= 4.0f;
    char *text;
    int helpId;

    switch (moby->phase) {
    case 0:
        if (isNear) {
            moby->phase = 1;
        }
        break;
    case 1:
        if (!isNear) {
            moby->phase = 0;
            break;
        }
        text = GetStr__Fi(0x7AE);
        HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
        if (HUD_PromptGetLastInput__FPCc(text) == 1) {
            moby->phase = 2;
            switch (moby->mode) {
            case 0:
                return;
            case 1:
                helpId = -409;
                break;
            case 2:
                helpId = -410;
                break;
            case 3:
                helpId = -411;
                break;
            case 4:
                helpId = -412;
                break;
            case 5:
                helpId = -413;
                break;
            case 6:
                helpId = -414;
                break;
            case 7:
                helpId = -415;
                break;
            case 8:
                helpId = -416;
                break;
            case 9:
                helpId = -417;
                break;
            case 10:
                helpId = -418;
                break;
            case 11:
                helpId = -419;
                break;
            case 12:
                helpId = -420;
                break;
            case 13:
                helpId = -421;
                break;
            case 14:
                helpId = -422;
                break;
            case 15:
                helpId = -423;
                break;
            case 16:
                helpId = -424;
                break;
            case 17:
                helpId = -425;
                break;
            case 18:
                helpId = -426;
                break;
            case 19:
                helpId = -427;
                break;
            case 20:
                helpId = -428;
                break;
            case 21:
                helpId = -429;
                break;
            case 22:
                helpId = -430;
                break;
            case 23:
                helpId = -431;
                break;
            case 24:
                helpId = -432;
                break;
            case 25:
                helpId = -433;
                break;
            case 26:
                helpId = -434;
                break;
            case 27:
                helpId = -435;
                break;
            case 28:
                helpId = -436;
                break;
            case 29:
                helpId = -437;
                break;
            case 30:
                helpId = -438;
                break;
            case 31:
                helpId = -439;
                break;
            }
            state->helpId = helpId;
            HUDHELP_ForgetHelpWasShown__Fi(helpId);
            HUDHELP_showHelp__FPCciUibT3(0, helpId, 0xFFFFFFFF, 0, 1);
        }
        break;
    case 2:
        if (!HUDHELP_IsHelpShowingWith__Fi(state->helpId)) {
            moby->phase = 0;
        } else if (!isNear) {
            HUDHELP_Hide__Fv();
            moby->phase = 0;
        }
        break;
    }
}

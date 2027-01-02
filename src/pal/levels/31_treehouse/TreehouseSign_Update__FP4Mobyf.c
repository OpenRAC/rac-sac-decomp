/* TreehouseSign_Update__FP4Mobyf -- 400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Offers to read the sign while the player stands next to it, then shows its
 * message box until the player answers.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
} Moby;

typedef struct PlayerControl {
    char pad_00[0x18];
    unsigned int flags;             /* 0x18 */
} PlayerControl;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_3C[0x44];
    PlayerControl control;          /* 0x080 */
    char pad_9C[0x1C8];
    unsigned int field_264;         /* 0x264 */
} PLAYER;

typedef struct SignParams {
    int reading;                    /* 0x00 */
} SignParams;

extern PLAYER *g_pActivePlayer;
extern const int D_L31_00286B08[];
extern char D_L31_0038A378[];

extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *second, char *third, int flags);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int sprintf(char *out, const char *format, ...);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, char *text, char *second, char *third);
extern int HUDDIAG_GetLastInput__Fv(void);

static __inline__ float DistanceSquared(const VEC3 *from, const VEC3 *to)
{
    float dx = to->x - from->x;
    float dy = to->y - from->y;
    float dz = to->z - from->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void ReleaseControl(PlayerControl *control)
{
    control->flags &= ~1;
}

/* Shows a prompt and returns the button that answered it. */
static __inline__ int AskPrompt(int id)
{
    char *text = GetStr__Fi(id);

    HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
    return HUD_PromptGetLastInput__FPCc(text);
}

void TreehouseSign_Update__FP4Mobyf(Moby *self, float dt)
{
    SignParams *params = self->params;
    PLAYER *player = g_pActivePlayer;
    int input;

    switch (params->reading) {
    case 0:
        if (DistanceSquared(&player->pos, &self->pos) < 1.0f && (player->field_264 & 2)) {
            if (AskPrompt(0x6C8) == 1)
                params->reading = 1;
        }
        break;
    case 1:
        CONTROLLER_SetActiveContext__FUi(0x800);
        sprintf(D_L31_0038A378, GetStr__Fi(D_L31_00286B08[self->mode]));
        HUDDIAG_Show__FUiPcN21(2, D_L31_0038A378, GetStr__Fi(0x71D), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1 || input == 2) {
            ReleaseControl(&player->control);
            params->reading = 0;
            CONTROLLER_SetActiveContext__FUi(2);
        }
        break;
    }
}

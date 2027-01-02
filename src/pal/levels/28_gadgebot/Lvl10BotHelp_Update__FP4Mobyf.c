/* Lvl10BotHelp_Update__FP4Mobyf -- 252 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Explains the reverse polarity door once, then, from the moment the player
 * enters the trigger, shows the help on the electrical arcs every minute and a
 * half. Stops when the bot is active.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct BotHelpParams {
    void *unk_00;                   /* 0x00 */
    const void *trigger;            /* 0x04 */
    struct Moby *bot;               /* 0x08 */
} BotHelpParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    BotHelpParams *params;          /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern const char D_L28_0023B7E0[];     /* "ht_botdoor_reverse_polarity" */
extern const char D_L28_0023B800[];     /* "ht_botdoor_electrical_arcs" */

extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(struct Moby *widget);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const void *trigger);

#define SHOW_HELP(text, id)                                                 \
    do {                                                                    \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);           \
    } while (0)

void Lvl10BotHelp_Update__FP4Mobyf(Moby *self, float dt)
{
    BotHelpParams *params = self->params;

    if (!HUDHELP_WasShown__Fi(-0x85))
        SHOW_HELP(D_L28_0023B7E0, -0x85);

    if (GadgetBotWidgetShared_IsActive__FP4Moby(params->bot))
        self->mode = 3;

    if (self->mode == 0) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->timer = 0.0f;
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 90.0f) {
            HUDHELP_ForgetHelpWasShown__Fi(-0x88);
            SHOW_HELP(D_L28_0023B800, -0x88);
            self->timer = 0.0f;
        }
    }
}

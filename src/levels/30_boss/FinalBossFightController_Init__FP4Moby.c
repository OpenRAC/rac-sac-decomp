/* FinalBossFightController_Init__FP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the linked mobys of the final boss fight, clears its state and the
 * help lines already shown, and refills the ammunition.
 */

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;               /* 0x30 */
    void *type;             /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
} Moby;

typedef struct {
    int unk_00;
    int status;             /* 0x04 */
} BossSuit;

typedef struct {
    int phase;              /* 0x00 */
    int suit;               /* 0x04 */
    BossSuit suits[3];      /* 0x08 */
    char pad_20[0x40];
    unsigned char unk_60;
    unsigned char unk_61;
    unsigned char unk_62;
} BossFightState;

typedef struct {
    Moby *moby;
} MobyLink;

typedef struct {
    MobyLink arena;         /* 0x00 */
    MobyLink klunk;         /* 0x04 */
    MobyLink links[4];      /* 0x08 */
} BossFightParams;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern MobyLink g_baPActive;
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void GADGET_ResetAllClankWeaponAmmoToRespectiveMax__Fb(int reset_special);
extern struct Player *g_pActivePlayer;
extern void PLAYER_SetAlwaysStrafe__FP6PLAYERb(struct Player *player, int enabled);
extern unsigned char D_L30_0030822D;

int FinalBossFightController_Init__FP4Moby(Moby *self)
{
    BossFightParams *params = self->params;
    BossFightState *state;
    int i;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->arena, 0) || !MOBY_InitMobyLink__FP8MobyLinkb(&params->klunk, 0)) {
        return 0;
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->links[0], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->links[1], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->links[2], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->links[3], 0);
    g_baPActive.moby = params->arena.moby;

    state = self->state;
    state->suit = 0;
    state->phase = 0;
    state->unk_60 = 0;
    state->unk_61 = 0;
    state->unk_62 = 0;
    for (i = 0; i < 3; i++) {
        state->suits[i].status = 0;
        state->suits[i].unk_00 = 0;
    }

    if (!GLOBAL_GetFlagBit__FUiUc(0x20, 0)) {
        D_L30_0030822D = 1;
    }
    HUDHELP_ForgetHelpWasShown__Fi(-0x1C3);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1C7);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1C4);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1C8);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1CA);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1C5);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1CB);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1C6);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1CC);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1D1);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1D2);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1CD);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1CE);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1CF);
    HUDHELP_ForgetHelpWasShown__Fi(-0x1D0);
    GADGET_ResetAllClankWeaponAmmoToRespectiveMax__Fb(1);
    PLAYER_SetAlwaysStrafe__FP6PLAYERb(g_pActivePlayer, 1);
    return 1;
}

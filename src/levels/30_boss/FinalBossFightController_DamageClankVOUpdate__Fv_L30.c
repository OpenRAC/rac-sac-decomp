/* FinalBossFightController_DamageClankVOUpdate__Fv -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the lines Klunk speaks when he hits Clank: the two taunts first, then
 * now and then one of the two hit lines.
 */

typedef struct {
    char pad_000[0x28C];
    int unk_28C;            /* 0x28C */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int rand(void);
extern const char D_L30_002951F8[];
extern const char D_L30_00295208[];
extern const char D_L30_00295218[];
extern const char D_L30_00295228[];

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ int RandomChance(float chance)
{
    return rand() * (1.0f / 2147483648.0f) <= chance;
}

void FinalBossFightController_DamageClankVOUpdate__Fv(void)
{
    if (g_pActivePlayer->unk_28C == 0 && !HUDHELP_IsHelpShowing__Fv()) {
        if (!HUDHELP_WasShown__Fi(-0x1C3)) {
            SHOW_HELP(D_L30_002951F8, -0x1C3);
        } else if (!HUDHELP_WasShown__Fi(-0x1C4) && HUDHELP_WasShown__Fi(-0x1C3)) {
            SHOW_HELP(D_L30_00295208, -0x1C4);
        } else if ((!HUDHELP_WasShown__Fi(-0x1CD) || !HUDHELP_WasShown__Fi(-0x1CE)) && (unsigned char)RandomChance(0.25f)) {
            if (HUDHELP_WasShown__Fi(-0x1CD) && !HUDHELP_WasShown__Fi(-0x1CE)) {
                SHOW_HELP(D_L30_00295218, -0x1CE);
            } else if ((HUDHELP_WasShown__Fi(-0x1CE) && !HUDHELP_WasShown__Fi(-0x1CD)) || (rand() & 1)) {
                SHOW_HELP(D_L30_00295228, -0x1CD);
            } else {
                SHOW_HELP(D_L30_00295218, -0x1CE);
            }
        }
    }
}

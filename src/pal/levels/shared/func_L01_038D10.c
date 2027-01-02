/* func_L01_038D10 -- 388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the timer of the random weapon switch and, when it runs out,
 * gives the active player one of the other weapons he owns.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int character;                  /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x344];
    unsigned int weapon;            /* 0x344 */
    char pad_348[8];
    int field_350;                  /* 0x350 */
    char pad_354[0x220];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x60];
    int field_60;                   /* 0x60 */
} GadgetData;

extern PLAYER *g_pActivePlayer;
typedef struct SwitchTimer {
    int frames;                     /* 0x00 */
} SwitchTimer;

extern SwitchTimer D_L01_00253FC8;

extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern int GADGET_IsGadgetOfCharAndOfType__F8PLR_TYPE7eGADGET12eGADGET_TYPE(int character, int gadget, int type);
extern int WEAPON_PlayerHasWeapon__FP6PLAYERUi(PLAYER *player, unsigned int id);
extern int GADGET_PlayerHasButItIsHidden__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int rand(void);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(PLAYER *player, unsigned int weapon);

static __inline__ int IsSwitchBlocked(void)
{
    int blocked = 0;

    if (PAUSEMODE_GetCurrentPauseScreen__Fv() != 0 || g_pActivePlayer->gadgets->character == 4)
        blocked = 1;
    return blocked;
}

void func_L01_038D10(void)
{
    unsigned char blocked = IsSwitchBlocked();

    if (!blocked) {
        PLAYER *player = g_pActivePlayer;
        unsigned int current;

        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
        player->field_350 = 0;
        current = player->weapon;
        if (--D_L01_00253FC8.frames <= 0) {
            unsigned int weapons[22];
            int count = 0;
            unsigned int i;

            for (i = 1; i < 22; i++) {
                if (GADGET_IsGadgetOfCharAndOfType__F8PLR_TYPE7eGADGET12eGADGET_TYPE(g_pActivePlayer->gadgets->character, i, 2)
                    && i != current
                    && WEAPON_PlayerHasWeapon__FP6PLAYERUi(player, i)
                    && !GADGET_PlayerHasButItIsHidden__FUi(i)
                    && GADGET_GetData__FUi(i)->field_60 != 0)
                    weapons[count++] = i;
            }
            if (count != 0)
                WEAPON_SetNextWeapon__FP6PLAYERUi(player, weapons[rand() % count]);
            D_L01_00253FC8.frames = 300;
        }
    }
}

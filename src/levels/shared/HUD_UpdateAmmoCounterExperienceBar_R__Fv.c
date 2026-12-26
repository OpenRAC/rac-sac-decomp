/* HUD_UpdateAmmoCounterExperienceBar_R__Fv -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the icon and the experience of the gadget in hand on the ammo
 * counter of the right hand: a filling bar, a full one, or none.
 */

typedef struct ItemDef {
    char pad_00[0x2C];
    int icon;                       /* 0x2C */
} ItemDef;

typedef struct PLAYER {
    char pad_000[0x344];
    unsigned int gadget;            /* 0x344 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern int D_L01_0025CD18;              /* mode of the ammo counter */
extern int D_L01_0025CDE4;              /* kind of bar: 0 none, 1 filling, 2 full */
extern unsigned int D_L01_0025CE64;     /* gadget shown */
extern unsigned int D_L01_0025CE68;     /* its power level */

extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int id);
extern int GADGET_CanGainLevel__FUi(unsigned int gadget);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern float GADGET_GetParametricXPToNextLevel__FUi(unsigned int gadget);
extern void HUD_SetAmmoCounterIcon_R__Fi(int icon);
extern void HUD_ResetAmmoCounterExpBarAnim_R__Fv(void);
extern void HUD_SetAmmoCounterParametricExperience_R__Ff(float experience);

static __inline__ int GetAmmoCounterMode(void)
{
    return D_L01_0025CD18;
}

void HUD_UpdateAmmoCounterExperienceBar_R__Fv(void)
{
    unsigned int gadget;

    if (GetAmmoCounterMode() == 1) {
        D_L01_0025CDE4 = 1;
    } else if (GetAmmoCounterMode() == 2 || GetAmmoCounterMode() == 3) {
        D_L01_0025CDE4 = 0;
    } else {
        gadget = g_pActivePlayer.player->gadget;
        if (gadget != 0) {
            HUD_SetAmmoCounterIcon_R__Fi(GADGET_GetDataDef__FUi(gadget)->icon);
            D_L01_0025CDE4 = 0;
            if (GADGET_IsWeapon__FUi(gadget)) {
                if (GADGET_CanGainLevel__FUi(gadget)) {
                    if (gadget != D_L01_0025CE64 ||
                        D_L01_0025CE68 != GADGET_GetCurrentPowerLevel__FUi(gadget)) {
                        HUD_ResetAmmoCounterExpBarAnim_R__Fv();
                    }
                    HUD_SetAmmoCounterParametricExperience_R__Ff(GADGET_GetParametricXPToNextLevel__FUi(gadget));
                    D_L01_0025CDE4 = 1;
                } else {
                    HUD_SetAmmoCounterParametricExperience_R__Ff(1.0f);
                    D_L01_0025CDE4 = 2;
                }
            }
        }
        D_L01_0025CE64 = gadget;
        D_L01_0025CE68 = GADGET_GetCurrentPowerLevel__FUi(gadget);
    }
}

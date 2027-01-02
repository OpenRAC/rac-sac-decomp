/* WeaponPickup_GiveWeapon__FP4Moby -- 660 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives the gadget of a pickup to the player, selects it when asked and shows
 * its help text or a one-line message with its name.
 *
 * The bit number of a stored gadget starts at 0 and the case of gadget 4 sets it to 0 again,
 * as in the original code.
 */

typedef struct PickupDef {
    unsigned int gadget;        /* 0x00 */
    float height;               /* 0x04 */
    char pad_08[8];
    int helpId;                 /* 0x10 */
    const char *helpText;       /* 0x14 */
    unsigned char helpFlag;     /* 0x18 */
} PickupDef;                    /* 0x1C */

typedef struct WeaponPickupState {
    char pad_00[0x84];
    unsigned char kind;         /* 0x84 */
} WeaponPickupState;

typedef struct WeaponPickupParams {
    unsigned char equip;        /* 0x00 */
    unsigned char fillAmmo;     /* 0x01 */
} WeaponPickupParams;

typedef struct Moby {
    char pad_00[0x54];
    WeaponPickupParams *params; /* 0x54 */
    WeaponPickupState *state;   /* 0x58 */
} Moby;

typedef struct GadgetData {
    int unk_00;                 /* 0x00 */
    unsigned int type;          /* 0x04 */
} GadgetData;

typedef struct GadgetState {
    char pad_00[0x44];
    int character;              /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x348];
    unsigned int nextGadget;    /* 0x348 */
    char pad_34C[0x228];
    GadgetState *gadgets;       /* 0x574 */
} PLAYER;

typedef struct GlobalVars {
    char pad_000[0xED8];
    unsigned int storedGadget;  /* 0xED8 */
} GlobalVars;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern const PickupDef D_L01_002AE628[];
extern char D_L01_003B2A50[];
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int equip);
extern void GADGET_FillAmmo__FUi(unsigned int gadget);
extern void GLOBAL_SetFlagBitU16__FUiUsUc(unsigned int flag, unsigned short value, unsigned char bit);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int full, unsigned int size);
extern int GADGET_GetCharOfGadget__F7eGADGET(int gadget);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_OneLinerForceOpenSound__Fv(void);
extern void HUD_ShowOneLiner__FPCcbi(const char *s, int b, int t);

static __inline__ unsigned int GetWeaponBit(unsigned int gadget)
{
    unsigned int bit = 0;

    switch (gadget) {
    case 4:
        bit = 0;
        break;
    case 2:
        bit = 1;
        break;
    case 9:
        bit = 2;
        break;
    case 7:
        bit = 3;
        break;
    case 8:
        bit = 4;
        break;
    case 10:
        bit = 5;
        break;
    case 5:
        bit = 7;
        break;
    }
    return bit;
}

static __inline__ void GetWeaponName(PLAYER *player, char *out, unsigned int gadget, unsigned int size)
{
    WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(player, out, gadget, GADGET_GetCurrentPowerLevel__FUi(gadget), 0, size);
}

void WeaponPickup_GiveWeapon__FP4Moby(Moby *self)
{
    const PickupDef *def = &D_L01_002AE628[self->state->kind];
    WeaponPickupParams *params = self->params;
    GadgetData *data;

    data = GADGET_GetData__FUi(def->gadget);
    GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(def->gadget, 1, data->type == 1 || data->type == 2);
    if (def->gadget >= 1 && def->gadget <= 10) {
        if (g_pActivePlayer->gadgets->character == 0) {
            GADGET_FillAmmo__FUi(def->gadget);
            g_pActivePlayer->nextGadget = def->gadget;
        } else {
            if (pGV->storedGadget != 0) {
                unsigned char bit = GetWeaponBit(pGV->storedGadget);

                GLOBAL_SetFlagBitU16__FUiUsUc(0x16, 1, bit);
                GLOBAL_SetFlagBitU16__FUiUsUc(0x94, 1, bit);
            }
            pGV->storedGadget = def->gadget;
        }
    } else if (def->gadget >= 11 && def->gadget <= 18) {
        if (params->fillAmmo) {
            GADGET_FillAmmo__FUi(def->gadget);
        }
        if (params->equip) {
            g_pActivePlayer->nextGadget = def->gadget;
        }
    } else if (def->gadget >= 24 && def->gadget <= 26) {
        if (params->equip) {
            g_pActivePlayer->nextGadget = def->gadget;
        }
    }
    if (def->helpId != 0) {
        HUDHELP_ForgetHelpWasShown__Fi(def->helpId);
        HUDHELP_showHelp__FPCciUibT3(def->helpText, def->helpId, 0xFFFFFFFF, def->helpFlag, 0);
    } else {
        char name[0x40];

        GetWeaponName(g_pActivePlayer, name, def->gadget, 0x40);
        if (GADGET_GetCharOfGadget__F7eGADGET(def->gadget) == 0 && g_pActivePlayer->gadgets->character != 0) {
            sprintf(D_L01_003B2A50, GetStr__Fi(0x733), name);
        } else {
            sprintf(D_L01_003B2A50, GetStr__Fi(0x732), name);
        }
        HUD_OneLinerForceOpenSound__Fv();
        HUD_ShowOneLiner__FPCcbi(D_L01_003B2A50, 0, 0x4B);
    }
}

/* GiveAmmo__21ClankSnowboardContent20ClankVehicleAmmoType -- 160 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fills the snowboard's ammo up to 8 and shows the new count together with a
 * line that names what was picked up.
 */

struct Moby;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct SnowboardState {
    char pad_000[0x1E];
    unsigned char onGround;     /* 0x01E */
    char pad_01F[0x31];
    float fallSpeed;            /* 0x050 */
    char pad_054[0x20];
    unsigned int vehicleFlags;  /* 0x074 */
    char pad_078[0x7C];
    float speed;                /* 0x0F4 */
    char pad_0F8[0x64];
    int anim;                   /* 0x15C */
    VEC2 mix;                   /* 0x160 */
    float mixSpeed;             /* 0x168 */
    int flags;                  /* 0x16C */
    int ammo;                   /* 0x170 */
} SnowboardState;

typedef struct Moby {
    char pad_00[0x58];
    SnowboardState *state;      /* 0x58 */
} Moby;

struct PLAYER;
struct ClankSnowboardContent;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int ammoName;      /* 0x5C */
} GadgetData;

extern Moby *g_cvPMoby;
extern struct { struct PLAYER *player; } g_pActivePlayer;
extern char D_L08_00321EE8[0x40];

extern void HUD_SetAmmoCounterAmmount__Fi(int amount);
extern void HUD_ShowAmmoCounter__Fi(int frames);
extern void HUD_OneLinerForceOpenSound__Fv(void);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void WEAPON_GetWeaponAmmoNameWithAmount__FP6PLAYERPcUiUiUiUi(struct PLAYER *player, char *out, unsigned int gadget, unsigned int name, unsigned int amount, unsigned int size);
extern void LOCDBASE_StringToNMixedCase__FPcUi(char *text, unsigned int size);
extern void HUD_ShowOneLiner__FPCcbi(const char *text, int flag, int frames);

void GiveAmmo__21ClankSnowboardContent20ClankVehicleAmmoType(struct ClankSnowboardContent *self, int type)
{
    SnowboardState *state = g_cvPMoby->state;
    int ammo = state->ammo;

    if (ammo != 8) {
        int added = 8 - ammo;
        unsigned int name;

        state->ammo = 8;
        HUD_SetAmmoCounterAmmount__Fi(8);
        HUD_ShowAmmoCounter__Fi(75);
        HUD_OneLinerForceOpenSound__Fv();
        name = GADGET_GetData__FUi(12)->ammoName;
        WEAPON_GetWeaponAmmoNameWithAmount__FP6PLAYERPcUiUiUiUi(
            g_pActivePlayer.player, D_L08_00321EE8, 12, name, added, 0x40);
        LOCDBASE_StringToNMixedCase__FPcUi(D_L08_00321EE8, 0x40);
        HUD_ShowOneLiner__FPCcbi(D_L08_00321EE8, 0, 75);
    }
}

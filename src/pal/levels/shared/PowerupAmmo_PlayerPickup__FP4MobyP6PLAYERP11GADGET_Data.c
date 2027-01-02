/* PowerupAmmo_PlayerPickup__FP4MobyP6PLAYERP11GADGET_Data -- 316 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives the ammo of a pickup to the player's gadget, up to its limit, shows the new
 * amount with a message, plays the pickup sound and starts the prompt time.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE { unsigned int bank, id; } SOUND_ASSET_HANDLE;

typedef struct GADGET_Level {
    char pad_00[0x40];
    unsigned int maxAmmo;                   /* 0x40 */
    unsigned int pickupAmmo;                /* 0x44 */
} GADGET_Level;

typedef struct GADGET_Data {
    char pad_00[0x10];
    GADGET_Level *levels[19];               /* 0x10 */
    unsigned int level;                     /* 0x5C */
    unsigned int ammo;                      /* 0x60 */
} GADGET_Data;

typedef struct PowerupAmmoData {
    char pad_00[0x18];
    unsigned char gadgetId;                 /* 0x18 */
    int unk_1C;                             /* 0x1C */
} PowerupAmmoData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    PowerupAmmoData *data;                  /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float remaining;                        /* 0x70 */
} Moby;

struct PLAYER;

extern SOUND_ASSET_HANDLE g_globalSoundHandle[];
extern char D_L01_003B2630[];
extern struct { int value; } D_L01_0026C724;

extern void HUD_SetAmmoCounterAmmount__Fi(int amount);
extern void HUD_ShowAmmoCounter__Fi(int time);
extern void WEAPON_GetWeaponAmmoNameWithAmount__FP6PLAYERPcUiUiUiUi(struct PLAYER *player, char *out,
    unsigned int gadgetId, unsigned int level, unsigned int amount, unsigned int size);
extern void LOCDBASE_StringToNMixedCase__FPcUi(char *text, unsigned int size);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle,
    const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void HUD_OneLinerForceOpenSound__Fv(void);
extern void HUD_ShowOneLiner__FPCcbi(const char *text, int b, int time);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *list, int index)
{
    return &list[index];
}

void PowerupAmmo_PlayerPickup__FP4MobyP6PLAYERP11GADGET_Data(Moby *self, struct PLAYER *player, GADGET_Data *gadget)
{
    PowerupAmmoData *data = self->data;
    GADGET_Level *level = gadget->levels[gadget->level];
    unsigned int pickup = level->pickupAmmo;
    unsigned int amount;

    if (level->maxAmmo < pickup + gadget->ammo) {
        amount = level->maxAmmo - gadget->ammo;
        gadget->ammo = level->maxAmmo;
    } else {
        gadget->ammo += pickup;
        amount = pickup;
    }
    HUD_SetAmmoCounterAmmount__Fi(gadget->ammo);
    HUD_ShowAmmoCounter__Fi(75);
    WEAPON_GetWeaponAmmoNameWithAmount__FP6PLAYERPcUiUiUiUi(player, D_L01_003B2630, data->gadgetId, gadget->level,
        amount, 128);
    LOCDBASE_StringToNMixedCase__FPcUi(D_L01_003B2630, 64);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GetSound(g_globalSoundHandle, 5), &self->pos, 1.0f, 1.0f, 1,
        1.0f, 1.0f, 1.0f);
    HUD_OneLinerForceOpenSound__Fv();
    HUD_ShowOneLiner__FPCcbi(D_L01_003B2630, 0, 75);
    self->flags |= 0x20;
    self->remaining = 2.5f;
    self->mode = 4;
    data->unk_1C = D_L01_0026C724.value;
}

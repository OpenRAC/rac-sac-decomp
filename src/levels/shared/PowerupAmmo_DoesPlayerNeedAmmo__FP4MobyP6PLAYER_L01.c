/* PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player can use the ammo of a pickup: he has the gadget and its
 * ammo is not at the limit of its level.
 */

typedef struct GADGET_Level {
    char pad_00[0x40];
    unsigned int maxAmmo;           /* 0x40 */
} GADGET_Level;

typedef struct GADGET_Data {
    char pad_00[0x10];
    GADGET_Level *levels[19];       /* 0x10 */
    unsigned int level;             /* 0x5C */
    unsigned int ammo;              /* 0x60 */
} GADGET_Data;

typedef struct PowerupAmmoData {
    char pad_00[0x18];
    unsigned char gadgetId;         /* 0x18 */
} PowerupAmmoData;

typedef struct Moby {
    char pad_00[0x54];
    PowerupAmmoData *data;          /* 0x54 */
} Moby;

struct PLAYER;

extern GADGET_Data *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);

int PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER(Moby *self, struct PLAYER *player)
{
    PowerupAmmoData *data = self->data;
    int useless = 0;
    GADGET_Data *gadget = GADGET_GetData__FUi(data->gadgetId);

    if (gadget->ammo == gadget->levels[gadget->level]->maxAmmo || !GADGET_PlayerHasGadget__FUi(data->gadgetId)) {
        useless = 1;
    }
    return !useless;
}

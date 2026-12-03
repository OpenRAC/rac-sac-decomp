struct GadgetDef {
    unsigned char reserved[0x40];
    int max_ammo;
};

struct Player {
    unsigned char reserved[0x344];
    unsigned int weapon;
};

extern const struct GadgetDef *GADGET_GetDataDef__FUi(unsigned int index);

int WEAPON_GetCurrWeapMaxAmmo__FP6PLAYER(const struct Player *player)
{
    return GADGET_GetDataDef__FUi(player->weapon)->max_ammo;
}

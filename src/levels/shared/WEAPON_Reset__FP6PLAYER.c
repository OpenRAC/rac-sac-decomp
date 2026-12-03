struct WeaponState {
    unsigned int field_00;
    unsigned int field_04;
    unsigned char reserved_08[0x28];
    unsigned int field_30;
    float field_34;
    unsigned char field_38;
    unsigned char field_39;
    unsigned char reserved_3a[2];
    unsigned int field_3c;
    unsigned int field_40;
};

struct Player {
    unsigned char reserved[0x338];
    struct WeaponState weapon;
};

void WEAPON_Reset__FP6PLAYER(struct Player *player)
{
    struct WeaponState *weapon = &player->weapon;

    weapon->field_30 = 0;
    weapon->field_34 = 1.0f;
    weapon->field_38 = 0;
    weapon->field_3c = 1;
    weapon->field_40 = 1;
    player->weapon.field_00 = 0;
    weapon->field_39 = 1;
    weapon->field_04 = 0;
}

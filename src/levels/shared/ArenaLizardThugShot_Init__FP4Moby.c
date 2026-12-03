struct ProjectileData {
    unsigned char reserved[4];
    const void *definition;
    unsigned char reserved_08[4];
    int field_0c;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ProjectileData *data;
};

extern unsigned char D_L03_2AF118[];

int ArenaLizardThugShot_Init__FP4Moby(struct Moby *projectile)
{
    struct ProjectileData *data = projectile->data;
    if (data != 0)
        data->definition = D_L03_2AF118;
    data->field_0c = 0;
    return 1;
}

struct ProjectileData {
    unsigned char reserved[4];
    const void *definition;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ProjectileData *data;
};

extern unsigned char D_L19_291D90[];

int BoltThiefBullet_Init__FP4Moby(struct Moby *projectile)
{
    struct ProjectileData *data = projectile->data;
    if (data != 0)
        data->definition = D_L19_291D90;
    return 1;
}

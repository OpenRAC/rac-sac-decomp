struct MobyType {
    unsigned char reserved[0x4B];
    unsigned char damage_source;
};

struct Moby {
    unsigned char reserved[0x40];
    const struct MobyType *type;
};

int ExplodingScubaTank_WasDamagedByPlayerWeapon__FP4Moby(const struct Moby *moby)
{
    int weapon = 0;

    if (moby != 0) {
        const struct MobyType *type = moby->type;
        unsigned char source;

        if (type != 0 && ((source = type->damage_source, source == 0xB) || source == 0xD || source == 0xE))
            weapon = 1;
    }
    return weapon;
}

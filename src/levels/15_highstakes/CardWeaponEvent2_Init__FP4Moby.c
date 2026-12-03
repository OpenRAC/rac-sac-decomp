struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Runtime {
    int field_0;
    int field_4;
};

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
    struct Runtime *runtime_data;
    unsigned char reserved_5c[0x14];
    int field_70;
};

int CardWeaponEvent2_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = moby->link_data;
    runtime = moby->runtime_data;
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0) != 0
        && MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0) != 0) {
        moby->field_70 = 0;
        runtime->field_4 = 2;
        runtime->field_0 = 0;
        return 1;
    }
    return 0;
}

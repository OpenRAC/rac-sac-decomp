struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Moby {
    unsigned char reserved_0[0x46];
    signed char field_46;
    unsigned char reserved_47[0xD];
    unsigned char *link_data;
};

int VehicleDeathTrigger_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;

    links = moby->link_data;
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    moby->field_46 = 0;
    return 1;
}

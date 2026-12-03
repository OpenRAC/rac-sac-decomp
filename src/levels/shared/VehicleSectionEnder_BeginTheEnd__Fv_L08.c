struct Moby {
    unsigned char reserved[0x45];
    unsigned char state;
};

extern struct Moby *D_L08_1F080C;

void VehicleSectionEnder_BeginTheEnd__Fv(void)
{
    if (D_L08_1F080C->state == 0)
        D_L08_1F080C->state = 1;
}

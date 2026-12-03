void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int hidden)
{
    unsigned int index = group;

    if (hidden != 0) {
        *mask &= ~(1U << index);
        return;
    }
    *mask |= 1U << index;
}

struct Moby {
    unsigned char reserved[0x74];
    unsigned short group_visibility;
};

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned int group, int enabled);

void MOBY_SetMeshGroupVisibility__FP4MobyUcb(struct Moby *moby, unsigned int group, int enabled)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->group_visibility, group & 0xFF, enabled);
}

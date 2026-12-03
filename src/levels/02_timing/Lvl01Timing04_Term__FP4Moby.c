/* Adapted from the measured sibling routine MoneyClipWeapon_Term__FP4Moby. */

struct Moby;

struct MobyData {
    struct Moby *child;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct MobyData *data;
};

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void Lvl01Timing04_Term__FP4Moby(struct Moby *moby)
{
    struct Moby *child = moby->data->child;
    if (child != 0)
        MOBY_DestroyMoby__FP4MobybN21(child, 1, 1, 1);
}

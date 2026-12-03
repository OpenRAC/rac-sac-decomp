/* LEVEL18.REL 0x0C8FE0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0C8FE4 (48 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
};

extern struct Moby *D_L18_2141F0;

int OperaButterflyVerse_Init__FP4Moby(struct Moby *moby)
{
    D_L18_2141F0 = moby;
    return MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)moby->link_data, 0) != 0;
}

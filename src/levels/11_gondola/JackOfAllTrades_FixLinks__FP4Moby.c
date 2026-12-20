/* JackOfAllTrades_FixLinks__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the navigation link and the moby link of this object, then
 * records the object pointer in a module global.
 */

struct Moby {
    char pad_00[0x54];          /* 0x00 */
    unsigned char *linkData;    /* 0x54 */
};

extern void Navigate_FixLinks__FP8Navigate(int);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);
extern struct Moby *D_L11_00284EB8;

void JackOfAllTrades_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *linkAddress;

    linkAddress = object->linkData;
    Navigate_FixLinks__FP8Navigate((int)linkAddress);
    MOBY_InitMobyLink__FP8MobyLinkb(linkAddress + 0x34, 0);
    D_L11_00284EB8 = object;
}

/* OmniKeyUberDoorUnlockLogic_Init__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the mobylink in this object's link data; when the link's first
 * word is set, marks the object's state byte and reports success.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_191B88.c.
 */

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);

struct Moby {
    char pad00[0x45];          /* 0x00 */
    unsigned char f45;         /* 0x45 */
    char pad46[0xE];           /* 0x46 */
    unsigned int *f54;         /* 0x54 link data */
};

int OmniKeyUberDoorUnlockLogic_Init__FP4Moby(struct Moby *self)
{
    unsigned int *links = self->f54;

    MOBY_InitMobyLink__FP8MobyLinkb(links, 0);
    if (links[0] == 0)
        return 0;
    self->f45 = 1;
    return 1;
}

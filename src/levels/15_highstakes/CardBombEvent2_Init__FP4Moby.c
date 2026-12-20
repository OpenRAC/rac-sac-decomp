/* CardBombEvent2_Init__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises two moby links and the runtime record of a card bomb event;
 * returns 1 when the first link initialises, otherwise 0.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/CardWeaponEvent2_Init__FP4Moby.c.
 */

struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Runtime {
    int field_0;                /* 0x00 */
    int field_4;                /* 0x04 */
    int field_8;                /* 0x08 */
    char pad_0c[4];
    int field_10;               /* 0x10 */
};

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;   /* 0x54 */
    struct Runtime *runtime_data; /* 0x58 */
    unsigned char reserved_5c[0x14];
    int field_70;               /* 0x70 */
};

int CardBombEvent2_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = moby->link_data;
    runtime = moby->runtime_data;
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0) == 0) {
        return 0;
    }
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    runtime->field_10 = 2;
    runtime->field_0 = 0;
    runtime->field_4 = 0;
    runtime->field_8 = 0;
    moby->field_70 = 0;
    return 1;
}

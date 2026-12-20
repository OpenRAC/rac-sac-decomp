/* CardTriviaEvent2_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Init for the second card trivia event: initialises the two moby links of the
 * object and, when both succeed, clears the object's field at 0x70 and the
 * runtime block; returns 1 on success and 0 otherwise.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/CardWeaponEvent2_Init__FP4Moby.c.
 */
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

int CardTriviaEvent2_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = moby->link_data;
    runtime = moby->runtime_data;
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0) != 0
        && MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0) != 0) {
        moby->field_70 = 0;
        runtime->field_0 = 0;
        runtime->field_4 = 0;
        return 1;
    }
    return 0;
}

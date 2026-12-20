/* CardGadgetBotEvent2_Init__FP4Moby -- 128 bytes. LEVEL15.REL 0x0BC290 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x54; 2 of 32 words differ.
 * Only the stores to the runtime block differ: retail stores the second
 * word before the first, while the attempt stores them in ascending order.
 * Everything else matches. Mismatch class: store scheduling / assignment
 * order.
 *
 * Initialises three consecutive mobylinks from the moby's link block and,
 * if all succeed, clears two runtime words and a field at offset 0x70,
 * returning 1; otherwise returns 0.
 *
 * Reopen by changing the runtime block's declaration (for example an array,
 * or the two fields declared in the opposite order), since the chained
 * assignment and reordered statements were already tried.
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

int CardGadgetBotEvent2_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = moby->link_data;
    runtime = moby->runtime_data;
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0) != 0
        && MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0) != 0
        && MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0) != 0) {
        runtime->field_0 = runtime->field_4 = 0;
        moby->field_70 = 0;
        return 1;
    }
    return 0;
}

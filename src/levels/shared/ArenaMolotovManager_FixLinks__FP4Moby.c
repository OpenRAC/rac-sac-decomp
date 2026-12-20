/* ArenaMolotovManager_FixLinks__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the trigger link array of the molotov manager's child record,
 * stores the returned status in the moby, then initialises the moby link.
 */

struct Moby;

typedef struct ArenaMolotovMoby {
    char pad_00[0x45];
    unsigned char status_45;    /* 0x45 */
    char pad_46[0xE];
    char *links;                /* 0x54 */
} ArenaMolotovMoby;

extern unsigned char GU_SetupTriggerLinkArray__FP11TriggerLinkUi(char *links, unsigned int count);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(char *link, int flag);

void ArenaMolotovManager_FixLinks__FP4Moby(struct Moby *self)
{
    ArenaMolotovMoby *moby = (ArenaMolotovMoby *)self;
    char *links = moby->links;

    moby->status_45 = GU_SetupTriggerLinkArray__FP11TriggerLinkUi(links, 5);
    MOBY_InitMobyLink__FP8MobyLinkb(links + 0x14, 0);
}

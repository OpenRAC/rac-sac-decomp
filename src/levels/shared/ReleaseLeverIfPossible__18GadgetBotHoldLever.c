/* ReleaseLeverIfPossible__18GadgetBotHoldLever -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the lever held by the bot when this hold is the one recorded
 * as the holder, then clears the stored lever handle.
 */

typedef struct GBHL_Ctl {
    char pad_00[0x3C];
    void *holder;               /* 0x3C */
} GBHL_Ctl;

typedef struct GBHL_Moby {
    char pad_00[0x58];
    GBHL_Ctl *ctl;              /* 0x58 */
} GBHL_Moby;

typedef struct GBHL_Rec {
    char pad_00[0x20];
    void *lever;                /* 0x20 */
} GBHL_Rec;

typedef struct GBHL_Bot {
    char pad_00[0xC];
    GBHL_Rec *rec;              /* 0x0C */
    GBHL_Moby *moby;            /* 0x10 */
} GBHL_Bot;

typedef struct GadgetBotHoldLever {
    char pad_00[0x4];
    GBHL_Bot *bot;              /* 0x04 */
} GadgetBotHoldLever;

extern void GadgetBotLever_Release__FP4MobyT0(void *lever, void *moby);

void ReleaseLeverIfPossible__18GadgetBotHoldLever(GadgetBotHoldLever *self)
{
    GBHL_Bot *bot = self->bot;
    GBHL_Moby *moby = bot->moby;
    GBHL_Rec *rec;

    if (moby->ctl->holder == self) {
        rec = bot->rec;
        if (rec->lever != 0) {
            GadgetBotLever_Release__FP4MobyT0(rec->lever, moby);
            rec->lever = 0;
        }
    }
}

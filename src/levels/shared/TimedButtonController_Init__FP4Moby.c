/* TimedButtonController_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a rhythm game controller: resolves its link, drops the animation
 * options when it keeps the current animation, and clears its state.
 * The result of the link lookup is not used.
 */

typedef struct MobyLink {
    struct Moby *moby;                      /* 0x00 */
} MobyLink;

typedef struct Controls {
    MobyLink link;                          /* 0x00 */
    char pad_04[6];
    unsigned char stopTranslator;           /* 0x0A */
    unsigned char startTranslator;          /* 0x0B */
    unsigned char unk_0C;                   /* 0x0C */
    unsigned char keepAnim;                 /* 0x0D */
} Controls;

typedef struct TimedButtonData {
    void *section;                          /* 0x00 */
    int unk_04;                             /* 0x04 */
    int unk_08;                             /* 0x08 */
    int result;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    int unk_18;                             /* 0x18 */
    unsigned char blocked;                  /* 0x1C */
} TimedButtonData;

typedef struct Moby {
    char pad_00[0x54];
    Controls *params;                       /* 0x54 */
    TimedButtonData *data;                  /* 0x58 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int TimedButtonController_Init__FP4Moby(Moby *moby)
{
    Controls *controls = moby->params;
    TimedButtonData *data = moby->data;

    MOBY_InitMobyLink__FP8MobyLinkb(&controls->link, 0);
    if (controls->keepAnim) {
        controls->unk_0C = 0;
        controls->startTranslator = 0;
        controls->stopTranslator = 0;
    }
    data->result = 2;
    data->unk_04 = 0;
    data->unk_08 = 0;
    data->unk_10 = 0;
    data->unk_14 = 0;
    data->blocked = 0;
    data->unk_18 = 0;
    return 1;
}

/* TreeHouse_PictureFrame_Init__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the frame's moby link and resets its attention getter. Returns 0
 * when the link has no moby.
 */

struct MobyLink;

typedef struct AttentionGetter {
    float values[6];
} AttentionGetter;

typedef struct PictureFrameState {
    int unk_00;                /* 0x00 */
    AttentionGetter attention; /* 0x04 */
    char pad_1C[0x4];
    int unk_20;                /* 0x20 */
} PictureFrameState;

typedef struct Moby {
    char pad_00[0x54];
    struct MobyLink *params;  /* 0x54 */
    PictureFrameState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer;              /* 0x70 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern void AttentionGetter_Reset__FP15AttentionGetterffff(AttentionGetter *getter, float a, float b, float c, float d);

int TreeHouse_PictureFrame_Init__FP4Moby(Moby *self)
{
    struct MobyLink *link = self->params;
    PictureFrameState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        return 0;
    }
    state->unk_00 = 0;
    state->unk_20 = 0;
    self->timer = 0.0f;
    AttentionGetter_Reset__FP15AttentionGetterffff(&state->attention, 1.0f, 0.1f, 0.2f, 3.0f);
    return 1;
}

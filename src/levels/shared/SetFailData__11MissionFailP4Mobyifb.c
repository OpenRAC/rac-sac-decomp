/* SetFailData__11MissionFailP4Mobyifb -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores what the mission-failed state needs to know before it starts.
 */

struct Moby;

typedef struct FailData {
    struct Moby *moby;              /* 0x00 */
    float time;                     /* 0x04 */
    int textId;                     /* 0x08 */
    float alpha;                    /* 0x0C */
    unsigned char unk_10;           /* 0x10 */
} FailData;

typedef struct StateContext {
    char pad_00[0xC];
    FailData *data;                 /* 0x0C */
} StateContext;

typedef struct MissionFail {
    char pad_00[0x4];
    StateContext *context;          /* 0x04 */
} MissionFail;

void SetFailData__11MissionFailP4Mobyifb(MissionFail *self, struct Moby *moby, int textId,
    float alpha, int flag)
{
    FailData *data = self->context->data;

    data->moby = moby;
    data->textId = textId;
    data->alpha = alpha;
    data->unk_10 = flag;
}

/* Begin__15MissionFailFall -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the data of the fatal fall, ends stealth and starts the ordinary
 * fall.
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

typedef struct MissionFailFall {
    char pad_00[0x4];
    StateContext *context;          /* 0x04 */
} MissionFailFall;

extern void CLANKSTEALTH_BreakStealth__Fv(void);
extern void Begin__4Fall(MissionFailFall *self);

void Begin__15MissionFailFall(MissionFailFall *self)
{
    FailData *data = self->context->data;

    data->textId = -1;
    data->time = 0.0f;
    data->alpha = 0.0f;
    data->moby = 0;
    CLANKSTEALTH_BreakStealth__Fv();
    Begin__4Fall(self);
}

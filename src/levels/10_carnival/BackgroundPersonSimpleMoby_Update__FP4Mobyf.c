/* BackgroundPersonSimpleMoby_Update__FP4Mobyf -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the background person when the player enters its create trigger, and
 * destroys it again when the player leaves its keep trigger.
 */

typedef struct Trigger Trigger;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct BackgroundPersonParams {
    int unk_00;
    Trigger *createTrigger;         /* 0x04 */
    Trigger *keepTrigger;           /* 0x08 */
} BackgroundPersonParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    BackgroundPersonParams *params; /* 0x54 */
} Moby;

extern Moby *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void BackgroundPersonSimpleMoby_Create__FP4Moby(Moby *moby);
extern void BackgroundPersonSimpleMoby_Destroy__FP4Moby(Moby *moby);

void BackgroundPersonSimpleMoby_Update__FP4Mobyf(Moby *moby, float dt)
{
    BackgroundPersonParams *params = moby->params;

    switch (moby->mode) {
    case 0:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->createTrigger, &g_pActivePlayer->pos))
            BackgroundPersonSimpleMoby_Create__FP4Moby(moby);
        break;
    case 1:
        if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->keepTrigger, &g_pActivePlayer->pos))
            BackgroundPersonSimpleMoby_Destroy__FP4Moby(moby);
        break;
    }
}

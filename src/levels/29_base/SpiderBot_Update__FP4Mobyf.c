/* SpiderBot_Update__FP4Mobyf -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a spider bot: spawns its force rope once it is active, runs its state
 * machine and looks for its target.
 */

struct ForceRopeConfig;
struct Alert_Config;
struct MATRIX4;

typedef struct Alert_Data {
    char pad_00[0x10];
    int level;                              /* 0x10 */
    char pad_14[0x28];
} Alert_Data;

typedef struct StateMachine {
    char pad_00[0x7C];
} StateMachine;

typedef struct SpiderBotData {
    char pad_00[0x20];
    struct Moby *forceRope;                 /* 0x20 */
    char pad_24[0x34];
    Alert_Data alert;                       /* 0x58 */
    StateMachine machine;                   /* 0x94 */
} SpiderBotData;

typedef struct SpiderBotParams {
    struct Moby *target;                    /* 0x00 */
} SpiderBotParams;

typedef struct Moby {
    float matrix[4][4];                     /* 0x00 */
    char pad_40[0x14];
    SpiderBotParams *params;                /* 0x54 */
    SpiderBotData *data;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

extern const struct ForceRopeConfig g_spiderBotForceRopeConfig;
extern const struct Alert_Config D_L29_002C1E40;

extern Moby *ForceRope_Spawn__FP4MobyPC15ForceRopeConfig(Moby *owner, const struct ForceRopeConfig *config);
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *target, Moby *moby,
    const struct Alert_Config *config, Alert_Data *data, const struct MATRIX4 *matrix, unsigned int flags);

void SpiderBot_Update__FP4Mobyf(Moby *moby, float dt)
{
    SpiderBotData *data = moby->data;
    SpiderBotParams *params = moby->params;

    if (data->forceRope == 0 && !(moby->flags & 8)) {
        data->forceRope = ForceRope_Spawn__FP4MobyPC15ForceRopeConfig(moby, &g_spiderBotForceRopeConfig);
    }
    Update__12StateMachinef(&data->machine, dt);
    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(params->target, moby, &D_L29_002C1E40,
        &data->alert, (const struct MATRIX4 *)moby->matrix, 2);
    if (data->alert.level == 1) {
        data->alert.level = 2;
    }
}

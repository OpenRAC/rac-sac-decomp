/* Init__17StaticMidge_StompPC16BasicChaseConfigP8NavigateP14AlertStateDataPCfUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the arguments and clears the timers and the rest of the state.
 */

typedef struct BasicChaseConfig BasicChaseConfig;
typedef struct Navigate Navigate;
typedef struct AlertStateData AlertStateData;

typedef struct StaticMidge_Stomp {
    char pad_00[0xC];
    Navigate *navigate;             /* 0x0C */
    const BasicChaseConfig *config; /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    int unk_20;                     /* 0x20 */
    AlertStateData *alert;          /* 0x24 */
    unsigned int level;             /* 0x28 */
    float timer;                    /* 0x2C */
    float stompTime;                /* 0x30 */
    const float *speed;             /* 0x34 */
    unsigned char targetSet;        /* 0x38 */
} StaticMidge_Stomp;

void Init__17StaticMidge_StompPC16BasicChaseConfigP8NavigateP14AlertStateDataPCfUi(StaticMidge_Stomp *self, const BasicChaseConfig *config, Navigate *navigate, AlertStateData *alert, const float *speed, unsigned int level)
{
    self->speed = speed;
    self->alert = alert;
    self->level = level;
    self->config = config;
    self->navigate = navigate;
    self->targetSet = 0;
    self->timer = 0.0f;
    self->stompTime = 0.0f;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
}

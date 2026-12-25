/* Init__13EnemyTakeDownPC19EnemyTakeDownConfigP4MobyP10Alert_DataP8NavigateT2PUc -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the configuration, objects and helpers the take-down state works with.
 */

struct Moby;
struct Alert_Data;
struct Navigate;
struct EnemyTakeDownConfig;

typedef struct EnemyTakeDown {
    char pad_00[0xC];
    const struct EnemyTakeDownConfig *config;   /* 0x0C */
    const unsigned char *joint;                 /* 0x10 */
    struct Moby *attachment;                    /* 0x14 */
    struct Moby *alertMoby;                     /* 0x18 */
    struct Alert_Data *alert;                   /* 0x1C */
    struct Navigate *navigate;                  /* 0x20 */
} EnemyTakeDown;

void Init__13EnemyTakeDownPC19EnemyTakeDownConfigP4MobyP10Alert_DataP8NavigateT2PUc(EnemyTakeDown *self, const struct EnemyTakeDownConfig *config, struct Moby *alertMoby, struct Alert_Data *alert, struct Navigate *navigate, struct Moby *attachment, const unsigned char *joint)
{
    self->config = config;
    self->alertMoby = alertMoby;
    self->alert = alert;
    self->attachment = attachment;
    self->joint = joint;
    self->navigate = navigate;
}

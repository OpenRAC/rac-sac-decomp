/* Update__11AlertPatrolf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the alert detection of the enemy, then runs the base
 * patrol update.
 */

struct Alert_Config;
struct Alert_Data;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateContext;

typedef struct AlertInfo {
    struct Alert_Data *data;            /* 0x00 */
    const struct Alert_Config *config;  /* 0x04 */
    Moby *moby;                         /* 0x08 */
} AlertInfo;

typedef struct AlertPatrol {
    int unk_00;
    StateContext *context;              /* 0x04 */
    char pad_08[0x24 - 0x08];
    AlertInfo *alert;                   /* 0x24 */
} AlertPatrol;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *eyes, const struct Alert_Config *config, struct Alert_Data *data, const MATRIX4 *matrix, unsigned int flags);
extern void Update__11EnemyPatrolf(AlertPatrol *self, float dt);

void Update__11AlertPatrolf(AlertPatrol *self, float dt)
{
    Moby *moby = self->context->moby;
    AlertInfo *alert = self->alert;

    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(alert->moby, moby, alert->config, alert->data, &moby->matrix, 2);
    Update__11EnemyPatrolf(self, dt);
}

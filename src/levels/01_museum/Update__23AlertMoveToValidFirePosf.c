/* Update__23AlertMoveToValidFirePosf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the alert detection of the enemy, then runs the base
 * move-to-firing-position update.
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

typedef struct AlertMoveToValidFirePos {
    int unk_00;
    StateContext *context;              /* 0x04 */
    char pad_08[0x28 - 0x08];
    AlertInfo *alert;                   /* 0x28 */
} AlertMoveToValidFirePos;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *eyes, const struct Alert_Config *config, struct Alert_Data *data, const MATRIX4 *matrix, unsigned int flags);
extern void Update__18MoveToValidFirePosf(AlertMoveToValidFirePos *self, float dt);

void Update__23AlertMoveToValidFirePosf(AlertMoveToValidFirePos *self, float dt)
{
    Moby *moby = self->context->moby;
    AlertInfo *alert = self->alert;

    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(alert->moby, moby, alert->config, alert->data, &moby->matrix, 2);
    Update__18MoveToValidFirePosf(self, dt);
}

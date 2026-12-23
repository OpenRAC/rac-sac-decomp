/* Update__15AlertIdleSearchf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the alert detection for the owner's moby, then the basic idle search
 * update.
 */

typedef struct Moby Moby;
typedef struct Alert_Config Alert_Config;
typedef struct Alert_Data Alert_Data;
typedef struct MATRIX4 MATRIX4;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                    /* 0x10 */
} StateMachine;

typedef struct {
    Alert_Data *data;              /* 0x00 */
    const Alert_Config *config;    /* 0x04 */
    Moby *moby;                    /* 0x08 */
} AlertBehaviorData;

typedef struct {
    char pad_00[0x4];
    StateMachine *machine;         /* 0x04 */
    char pad_08[0xC];
    AlertBehaviorData *alert;      /* 0x14 */
    unsigned int level;            /* 0x18 */
} AlertIdleSearch;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
    Moby *moby, Moby *owner, const Alert_Config *config, Alert_Data *data, const MATRIX4 *matrix, unsigned int level);
extern void Update__10IdleSearchf(AlertIdleSearch *self, float dt);

void Update__15AlertIdleSearchf(AlertIdleSearch *self, float dt)
{
    Moby *moby = self->machine->moby;
    AlertBehaviorData *alert = self->alert;

    /* a moby starts with its matrix */
    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
        alert->moby, moby, alert->config, alert->data, (const MATRIX4 *)moby, self->level);
    Update__10IdleSearchf(self, dt);
}

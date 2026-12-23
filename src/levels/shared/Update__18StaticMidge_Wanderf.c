/* Update__18StaticMidge_Wanderf -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for intruders unless detection is off, then runs the common wander update.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Alert_Data {
    char pad_00[0x34];
} Alert_Data;

typedef struct MidgeVars {
    char pad_00[0x20];
    Alert_Data alert;           /* 0x20 */
    unsigned char noAlert;      /* 0x54 */
} MidgeVars;

typedef struct MidgeParams {
    char pad_00[0x34];
    struct Moby *target;        /* 0x34 */
    char pad_38[0xB];
    unsigned char fullAlert;    /* 0x43 */
} MidgeParams;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    MidgeParams *params;        /* 0x54 */
    MidgeVars *vars;            /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct StaticMidge_Wander {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} StaticMidge_Wander;

extern const char D_L19_002BC4E8[];

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
    Moby *target, Moby *moby, const void *config, Alert_Data *data, const MATRIX4 *matrix, unsigned int level);
extern void Update__14BasicNavWanderf(StaticMidge_Wander *self, float dt);

void Update__18StaticMidge_Wanderf(StaticMidge_Wander *self, float dt)
{
    Moby *moby = self->machine->moby;
    MidgeVars *vars = moby->vars;
    MidgeParams *params = moby->params;

    if (!vars->noAlert) {
        unsigned int level = params->fullAlert ? 2 : 1;

        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(params->target, moby,
            D_L19_002BC4E8, &vars->alert, &moby->matrix, level);
    }
    Update__14BasicNavWanderf(self, dt);
}

/* Expat_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages an expat. Most kinds of damage also raise its alert, with the place the
 * attack came from as the position to investigate.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct EnemyStateMachine {
    void *first;                            /* 0x00 */
} EnemyStateMachine;

typedef struct AlertData {
    char pad_00[8];
    float targetX;                          /* 0x08 */
    float targetZ;                          /* 0x0C */
    char pad_10[8];
    const void *config;                     /* 0x18 */
    char pad_1C[0x18];
} AlertData;

typedef struct ExpatData {
    char pad_00[0x20];
    AlertData alert;                        /* 0x20 */
    EnemyStateMachine machine;              /* 0x54 */
} ExpatData;

typedef struct ExpatParams {
    char pad_00[0x38];
    struct Moby *alertController;           /* 0x38 */
} ExpatParams;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00, position in the last row */
    char pad_40[0x14];
    ExpatParams *params;                    /* 0x54 */
    ExpatData *state;                       /* 0x58 */
} Moby;

extern int Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
    Moby *controller, Moby *moby, const void *config, AlertData *alert, const MATRIX4 *matrix, const VEC3 *source,
    unsigned int level);
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    EnemyStateMachine *self, float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact,
    Moby *source);

static __inline__ int RaisesAlert(int type)
{
    return type != 14;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int Expat_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type,
    int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    ExpatData *data = moby->state;
    ExpatParams *params = moby->params;

    if (RaisesAlert(type)) {
        VEC3 from;

        if (position != 0) {
            Copy(&from, position);
        } else if (source != 0) {
            Copy(&from, &source->matrix.row[3]);
        } else if (direction != 0) {
            Add(&from, &moby->matrix.row[3], direction);
        }
        if (Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
                params->alertController, moby, data->alert.config, &data->alert, &moby->matrix, &from, 2) == 1) {
            data->alert.targetX = from.x;
            data->alert.targetZ = from.z;
        }
    }
    return HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&data->machine,
        damage, type, strength, position, direction, source);
}

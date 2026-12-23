/* Lvl01Tank_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the tank: a hit from another enemy wins a skill point, most hits raise the
 * alarm, and the state machine takes the damage.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int shrapnel;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
} Moby;

typedef struct Alert_Config Alert_Config;

typedef struct Alert_Data {
    int unk_00;
} Alert_Data;

typedef struct EnemyStateMachine {
    char pad_00[0x14];
} EnemyStateMachine;

typedef struct TankParams {
    char pad_00[0x34];
    Moby *alert;                    /* 0x34 */
} TankParams;

typedef struct TankState {
    char pad_00[0x20];
    EnemyStateMachine machine;      /* 0x20 */
    Alert_Data alert;               /* 0x34 */
} TankState;

/* Progress of the skill points: 1 to 0x3F while running, 0x80 when just won. */
typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char state;            /* 0x0C */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern const Alert_Config D_L01_002AC8F8;

extern void Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
    Moby *alert, Moby *moby, const Alert_Config *config, Alert_Data *data, const MATRIX4 *matrix,
    const VEC3 *direction, unsigned int flags);
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    EnemyStateMachine *self, float damage, int type, int strength, const VEC4 *direction,
    const VEC4 *impact, Moby *source);

static __inline__ int IsRunning(unsigned char state)
{
    return state > 0 && state < 0x40;
}

/* Every kind of damage but type 14 is noticed. */
static __inline__ int RaisesAlarm(int type)
{
    return type != 14;
}

int Lvl01Tank_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact,
    Moby *source)
{
    TankParams *params = self->params;
    TankState *state = self->state;

    if (IsRunning(g_skillPointTempData.state) && source != 0
        && (source->type->category == 11 || source->type->category == 13))
        g_skillPointTempData.state = 0x80;
    if (RaisesAlarm(type))
        Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
            params->alert, self, &D_L01_002AC8F8, &state->alert, &self->matrix,
            (const VEC3 *)direction, 2);
    return HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &state->machine, damage, type, strength, direction, impact, source);
}

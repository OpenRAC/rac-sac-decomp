/* NightWatchmanMobile_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a patrolling night watchman: notes hits that spoil a skill point,
 * raises the alert and passes the damage on to his state machine.
 */

struct VEC3;
struct VEC4;
struct MATRIX4;
struct Alert_Config;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char progress;     /* 0x0C: 0x80 = failed */
} SkillPointTempData;

typedef struct Alert_Data {
    char pad_00[0x5C];
} Alert_Data;

typedef struct EnemyStateMachine {
    char pad_00[0x14];
} EnemyStateMachine;

typedef struct NightWatchmanMobileContent {
    char pad_00[0x38];
    Alert_Data alert;           /* 0x38 */
    EnemyStateMachine machine;  /* 0x94 */
} NightWatchmanMobileContent;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;     /* 0x4B */
} MobyType;

struct Moby;

typedef struct NightWatchmanMobileParams {
    char pad_00[0x34];
    struct Moby *alert;         /* 0x34 */
} NightWatchmanMobileParams;

/* A moby begins with its matrix. */
typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x10];
    NightWatchmanMobileParams *params;  /* 0x54 */
    NightWatchmanMobileContent *state;  /* 0x58 */
} Moby;

extern SkillPointTempData g_skillPointTempData;
extern const struct Alert_Config D_L01_002AD480;
extern int Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
    Moby *alert, Moby *enemy, const struct Alert_Config *config, Alert_Data *data, const struct MATRIX4 *matrix,
    const struct VEC3 *direction, unsigned int level);
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    EnemyStateMachine *machine, float damage, int type, int strength, const struct VEC4 *direction,
    const struct VEC4 *impact, Moby *source);

/* Damage of this type goes unnoticed by the other guards. */
static __inline__ int IsSilentDamage(int type)
{
    return type == 14;
}

int NightWatchmanMobile_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const struct VEC4 *direction, const struct VEC4 *impact,
    Moby *source)
{
    NightWatchmanMobileParams *params = self->params;
    NightWatchmanMobileContent *content = self->state;

    if (g_skillPointTempData.progress > 0 && g_skillPointTempData.progress < 64 && source != 0
        && (source->type->category == 11 || source->type->category == 13)) {
        g_skillPointTempData.progress = 0x80;
    }
    if (!IsSilentDamage(type)) {
        Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
            params->alert, self, &D_L01_002AD480, &content->alert, (const struct MATRIX4 *)self,
            (const struct VEC3 *)direction, 2);
    }
    return HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &content->machine, damage, type, strength, direction, impact, source);
}

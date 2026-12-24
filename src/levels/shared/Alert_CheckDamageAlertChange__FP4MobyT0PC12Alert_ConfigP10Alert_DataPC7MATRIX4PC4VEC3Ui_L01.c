/* Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the threat level of an enemy that was hit, depending on whether it
 * perceives the hero. Returns the resulting level. Levels 0 and 1 are separate
 * cases with the same body, and level 2 repeats the perception test already
 * passed above, both as in the original code.
 */

typedef struct Alert_State {
    char pad_00[0x10];
    unsigned char damaged;       /* 0x10 */
} Alert_State;

typedef struct Moby {
    char pad_00[0x58];
    Alert_State *state;          /* 0x58 */
} Moby;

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
    VEC4 right;                  /* 0x00 */
    VEC4 up;                     /* 0x10 */
    VEC4 forward;                /* 0x20 */
    VEC4 pos;                    /* 0x30 */
} MATRIX4;

typedef struct Alert_Config {
    float nearCosAngle;          /* 0x00 */
    float nearRange;             /* 0x04 */
    float cosAngle;              /* 0x08 */
    float range;                 /* 0x0C */
    char pad_10[0x0C];
    float eyeOffset;             /* 0x1C */
    float height;                /* 0x20 */
    float touchRadius;           /* 0x24 */
    int (*canSeeHero)();         /* 0x28 */
} Alert_Config;

typedef struct Alert_Data {
    int timer;                   /* 0x00 */
    float touchTime;             /* 0x04 */
    float targetX;               /* 0x08 */
    float targetZ;               /* 0x0C */
    int level;                   /* 0x10 */
} Alert_Data;

extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int index);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict,
                                                     int useBone);
extern int Alert_CanEnemyPerceiveHero__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_Configb(
    Moby *alert, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config,
    int isNear);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
    Moby *alert, Moby *enemy, Alert_Data *data, int level, const VEC3 *pos);

int Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
    Moby *alert, Moby *enemy, const Alert_Config *config, Alert_Data *data, const MATRIX4 *eye,
    const VEC3 *source, unsigned int flags)
{
    VEC3 target;

    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(ENEMYTARGET_GetTargetMoby__FUi(0), &target, 0, 0);
    alert->state->damaged = 1;

    if (!Alert_CanEnemyPerceiveHero__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_Configb(alert, eye, &target,
                                                                              config, 1)) {
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(alert, enemy, data, 1, 0);
    } else {
        switch (data->level) {
        case 0:
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(alert, enemy, data, 2, source);
            break;
        case 1:
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(alert, enemy, data, 2, source);
            break;
        case 2:
            data->targetX = source->x;
            data->targetZ = source->z;
            data->timer = 0;
            if (Alert_CanEnemyPerceiveHero__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_Configb(
                    alert, eye, &target, config, 1))
                Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(alert, enemy, data, 3, 0);
            break;
        case 3:
            data->timer = 0;
            break;
        }
    }
    return data->level;
}

/* Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui -- 1552 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates how an enemy detects the player: depending on the current threat
 * level it checks alarms, sounds, touch and sight, raises or lowers the level,
 * and returns the level that results.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3 __attribute__((aligned(16)));

typedef struct VEC4 {
    float x, y, z, w;
} VEC4 __attribute__((aligned(16)));

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC3 pos;                               /* 0x30 */
} MATRIX4;

typedef struct AlertParams {
    const void *trigger;                    /* 0x00 */
} AlertParams;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    void *type;                             /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    AlertParams *params;                    /* 0x54 */
} Moby;

typedef struct Alert_Config {
    char pad_00[0x10];
    float hearingRange;                     /* 0x10 */
    float hearingLevel;                     /* 0x14 */
} Alert_Config;

typedef struct Alert_Data {
    float timer;                            /* 0x00 */
    int unk_04;                             /* 0x04 */
    float lastX;                            /* 0x08 */
    float lastZ;                            /* 0x0C */
    int level;                              /* 0x10 */
} Alert_Data;

typedef struct PlayerGlobals {
    Moby *active;                           /* 0x00 */
} PlayerGlobals;

typedef struct AlertGlobals {
    unsigned int lastSearchFrame;           /* 0x00 */
} AlertGlobals;

extern PlayerGlobals g_pActivePlayer;
extern VEC3 g_zeroVec3;
extern unsigned int g_frameCount;
extern AlertGlobals D_L01_0026B280;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *moby, VEC3 *pos);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *moby, Moby *enemy, Alert_Data *data, int level, const VEC3 *pos);
extern int AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(const VEC3 *listener, float level, float range, VEC3 *pos, unsigned int mask, unsigned int age);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int Alert_InDetectArea__FP4Moby(Moby *moby);
extern int Alert_CheckTouchedByAnEnemy__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigP10Alert_DataUi(Moby *moby, Moby *enemy, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config, Alert_Data *data, unsigned int flags);
extern int Alert_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(Moby *moby, Moby *enemy, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config, unsigned char alerted, unsigned int flags);
extern void CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(Moby *player, Moby *moby, int priority, unsigned char force, const VEC3 *offset);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *self, Moby *enemy, const Alert_Config *config, Alert_Data *data, const MATRIX4 *eye, unsigned int flags)
{
    AlertParams *params = self->params;
    VEC3 target;
    VEC3 aim;
    VEC3 pos;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &aim);
    switch (data->level) {
    case 0:
        if ((flags & 2) && Alert_CheckAlerted__FP4MobyP4VEC3(self, &pos)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, &pos);
            return data->level;
        }
        if (!(flags & 0x10) && AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(&eye->pos, config->hearingLevel, config->hearingRange, &pos, 0x81, 0x32)) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &pos)) {
                Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 2, &pos);
            }
            return data->level;
        }
        if (Alert_InDetectArea__FP4Moby(self)) {
            if (Alert_CheckTouchedByAnEnemy__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigP10Alert_DataUi(self, enemy, eye, &target, config, data, flags)) {
                Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, 0);
            } else if (Alert_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(self, enemy, eye, &aim, config, 0, flags)) {
                Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, 0);
            }
        }
        break;
    case 1:
        data->timer += 1.0f / 25.0f;
        if (data->timer >= 5.0f) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 2, &eye->pos);
            return data->level;
        }
        if (!Alert_InDetectArea__FP4Moby(self)) {
            return data->level;
        }
        if (Alert_CheckTouchedByAnEnemy__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigP10Alert_DataUi(self, enemy, eye, &target, config, data, flags)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, 0);
            break;
        }
        if (!(flags & 0x10) && AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(&eye->pos, config->hearingLevel, config->hearingRange, 0, 0x81, 0x32)) {
            data->timer = 0.0f;
        }
        if ((flags & 2) && Alert_CheckAlerted__FP4MobyP4VEC3(self, &pos)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 2, &pos);
            return data->level;
        }
        if (Alert_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(self, enemy, eye, &aim, config, 1, flags)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, 0);
        }
        break;
    case 2: {
        VEC3 alarmPos;
        VEC3 soundPos;

        if ((flags & 2) && Alert_CheckAlerted__FP4MobyP4VEC3(self, &pos)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, &pos);
            return data->level;
        }
        CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(g_pActivePlayer.active, enemy, 10, 0, &g_zeroVec3);
        data->timer += 1.0f / 25.0f;
        if (data->timer >= 9.0f) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 0, 0);
            break;
        }
        if (!Alert_InDetectArea__FP4Moby(self)) {
            return data->level;
        }
        if (Alert_CheckTouchedByAnEnemy__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigP10Alert_DataUi(self, enemy, eye, &target, config, data, flags)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, 0);
            break;
        }
        if (Alert_CheckAlerted__FP4MobyP4VEC3(self, &alarmPos)) {
            data->lastX = alarmPos.x;
            data->lastZ = alarmPos.z;
        } else if (!(flags & 0x10) && AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(&eye->pos, config->hearingLevel, config->hearingRange, &soundPos, 0x81, 0x32)) {
            data->lastX = soundPos.x;
            data->lastZ = soundPos.z;
            data->timer = 0.0f;
            return data->level;
        }
        if (Alert_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(self, enemy, eye, &aim, config, 1, flags)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 3, 0);
        }
        break;
    }
    case 3:
        D_L01_0026B280.lastSearchFrame = g_frameCount;
        if (DistanceSquared(&enemy->matrix.pos, &g_pActivePlayer.active->matrix.pos) <= 4.0f) {
            CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(g_pActivePlayer.active, enemy, 40, 0, &g_zeroVec3);
        } else {
            CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(g_pActivePlayer.active, enemy, 20, 0, &g_zeroVec3);
        }
        data->timer += 1.0f / 25.0f;
        if (data->timer >= 5.0f) {
            pos.x = data->lastX;
            pos.y = 0.0f;
            pos.z = data->lastZ;
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 2, &pos);
            return data->level;
        }
        if (!Alert_InDetectArea__FP4Moby(self)) {
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self, enemy, data, 1, 0);
            break;
        }
        if (Alert_CheckTouchedByAnEnemy__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigP10Alert_DataUi(self, enemy, eye, &target, config, data, flags)
            || Alert_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(self, enemy, eye, &aim, config, 1, flags)) {
            data->timer = 0.0f;
            data->lastX = target.x;
            data->lastZ = target.z;
            Alert_SetAlerted__FP4MobyPC4VEC3(self, &target);
        }
        self->mode = 1;
        break;
    }
    return data->level;
}

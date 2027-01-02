/* GCSTRAWLER_IdleStateEnter__FPv -- 460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enter handler of the idle state: starts the tractor beam if it is off and the
 * first turret is active, sets the delay of each turret, starts the hovering
 * motion, starts the wild firing of the first turret and activates the two others.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSENEMY_MotorInstance {
    void (*update)(void);                   /* 0x00 */
    char pad_04[0x54];
} GCSENEMY_MotorInstance;

typedef struct GCSENEMY_Motor {
    GCSENEMY_MotorInstance instances[3];    /* 0x000 */
    unsigned int first;                     /* 0x108 */
    unsigned int count;                     /* 0x10C */
} GCSENEMY_Motor;

typedef struct GCSENEMY_Turret {
    char pad_00[0x2C];
    unsigned char active;                   /* 0x2C */
    char pad_2D[3];
} GCSENEMY_Turret;

typedef struct GCSENEMY_TurretConfig {
    int field_00;                           /* 0x00 */
    float delay;                            /* 0x04 */
    int field_08;                           /* 0x08 */
} GCSENEMY_TurretConfig;

typedef struct GCSTRAWLER_Config {
    char pad_00[0x54];
    float delay;                            /* 0x54 */
    float period;                           /* 0x58 */
    GCSENEMY_TurretConfig turrets[3];       /* 0x5C */
    char hover[0x18];                       /* 0x80 */
} GCSTRAWLER_Config;

typedef struct GCSSOUND_Handle {
    int id[4];
} GCSSOUND_Handle;

typedef struct GCSTRAWLER_Actor {
    char pad_000[0xB];
    unsigned char tractorOn;                /* 0x00B */
    float delays[3];                        /* 0x00C */
    char pad_018[0x154];
    GCSENEMY_Motor motor;                   /* 0x16C */
    char pad_27C[0x38];
    GCSENEMY_Turret turrets[3];             /* 0x2B4 */
    GCSTRAWLER_Config *config;              /* 0x344 */
    char pad_348[0x130];
    float alpha;                            /* 0x478 */
    char pad_47C[0x54];
    GCSSOUND_Handle tractorSound;           /* 0x4D0 */
} GCSTRAWLER_Actor;

extern MATRIX43 D_L24_003A3078;
extern VEC3 D_L24_003A2EEC;

extern void GCS_StartTractorClank__Fv(void);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);
extern void GCSTRAWLER_RenderTractor__FP16GCSTRAWLER_Actor(GCSTRAWLER_Actor *self);
extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void);
extern void *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(GCSENEMY_Motor *motor, void (*update)(void), float rate);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(void *data, const void *config);
extern void GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(GCSENEMY_Turret *turret, const GCSENEMY_TurretConfig *config, int enable);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(GCSENEMY_Turret *turret, const GCSENEMY_TurretConfig *config, float delay, float period);

static __inline__ unsigned char IsActive(const GCSENEMY_Motor *motor, void (*update)(void))
{
    if (motor->count == 0) {
        return 0;
    }
    return motor->instances[(motor->first + motor->count - 1) % 3].update == update;
}

/* Activates a turret; its period is scaled by the enemy attack delay coefficient. */
static __inline__ void ActivateTurret(GCSENEMY_Turret *turret, const GCSENEMY_TurretConfig *config, float delay, float period)
{
    GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(turret, config, delay,
        period * MobyUtil_GetEnemyAttackDelayCoefficient__Fv());
}

void GCSTRAWLER_IdleStateEnter__FPv(void *object)
{
    GCSTRAWLER_Actor *self = (GCSTRAWLER_Actor *)object;
    GCSTRAWLER_Config *config = self->config;
    float delay;
    int i;

    if (!self->tractorOn && self->turrets[0].active) {
        VEC3 pos;

        self->tractorOn = 1;
        GCS_StartTractorClank__Fv();
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&pos, &D_L24_003A3078, &D_L24_003A2EEC);
        GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(15, &pos, &self->tractorSound, 0, 0);
        GCSTRAWLER_RenderTractor__FP16GCSTRAWLER_Actor(self);
    }
    delay = config->delay;
    for (i = 0; i < 3; i++) {
        self->delays[i] = delay + config->turrets[i].delay;
    }
    if (!IsActive(&self->motor, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf)) {
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
            GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&self->motor,
                GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f)),
            config->hover);
    }
    GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(&self->turrets[0], &self->config->turrets[0], 1);
    ActivateTurret(&self->turrets[1], &self->config->turrets[1], config->delay, config->period);
    ActivateTurret(&self->turrets[2], &self->config->turrets[2], config->delay, config->period);
    self->alpha = 0.0f;
}

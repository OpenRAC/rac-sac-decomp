/* GCSLETTER_IdleStateEnter__FPv -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enters the idle state of a letter: takes the idle time and starts the hover
 * motor, unless that is already the newest motor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSMINI_IdleStateEnter__FPv.c.
 */

struct MATRIX43;
struct MotorData;
typedef void (*MotorUpdate)(struct MATRIX43 *matrix, struct MotorData *data, float dt);

typedef struct MotorInstance {
    MotorUpdate update;             /* 0x00 */
    char pad_04[0x54];
} MotorInstance;

typedef struct Motor {
    MotorInstance slot[3];          /* 0x000 */
    unsigned int first;             /* 0x108 */
    unsigned int count;             /* 0x10C */
} Motor;

typedef struct GCSLETTER_Config {
    char pad_00[0x3C];
    float idleTime;                 /* 0x3C */
    char pad_40[4];
    char hover[4];                  /* 0x44 */
} GCSLETTER_Config;

typedef struct GCSLETTER_Actor {
    char pad_000[8];
    float timer;                    /* 0x008 */
    char pad_00C[0xF4];
    Motor motor;                    /* 0x100 */
    char pad_210[0x34];
    GCSLETTER_Config *config;       /* 0x244 */
} GCSLETTER_Actor;

extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(struct MATRIX43 *matrix, struct MotorData *data, float dt);
extern struct MotorData *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(Motor *motor, MotorUpdate update, float blendTime);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(struct MotorData *data, const char *config);

static __inline__ unsigned char IsNewest(const Motor *motor, MotorUpdate update)
{
    if (motor->count == 0) {
        return 0;
    }
    return motor->slot[(motor->first + motor->count - 1) % 3].update == update;
}

void GCSLETTER_IdleStateEnter__FPv(GCSLETTER_Actor *self)
{
    GCSLETTER_Config *config = self->config;

    self->timer = config->idleTime;
    if (!IsNewest(&self->motor, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf)) {
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
            GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&self->motor,
                GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f)),
            config->hover);
    }
}

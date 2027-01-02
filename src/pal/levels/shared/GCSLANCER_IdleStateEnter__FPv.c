/* GCSLANCER_IdleStateEnter__FPv -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enters the idle state of a lancer: picks a wait time from the
 * configuration, starts the hover motor unless it is already the newest one,
 * and resets the strafe offset, the speed and the position.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10BE98.c.
 */

typedef void (*MotorUpdate)(void *m, void *data, float weight);

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    MotorUpdate update;  /* 0x00 */
    char pad_04[0x54];
} GCSENEMY_MotorSlot;

typedef struct {
    GCSENEMY_MotorSlot slot[3]; /* 0x000 */
    unsigned int first;         /* 0x108 */
    unsigned int count;         /* 0x10C */
} GCSENEMY_Motor;

typedef struct {
    char pad_00[0x34];
    float idleTime;       /* 0x34 */
    char pad_38[0x24];
    float idleTimeRandom; /* 0x5C */
    char pad_60[0x18];
    char hoverMotor[1];   /* 0x78 */
} GCSLANCER_Config;

typedef struct {
    char pad_00[8];
    float time;               /* 0x008 */
    int unk_0C;               /* 0x00C */
    float unk_10[3];          /* 0x010 */
    VEC3 unk_1C;              /* 0x01C */
    char pad_28[0x90];
    VEC3 pos;                 /* 0x0B8 */
    char pad_C4[4];
    GCSENEMY_Motor motor;     /* 0x0C8 */
    char pad_1D8[0x4C];
    GCSLANCER_Config *config; /* 0x224 */
    char pad_228[0x74];
    int unk_29C;              /* 0x29C */
} GCSLANCER_Actor;

extern int rand(void);
extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *m, void *data, float weight);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(GCSENEMY_Motor *motor, MotorUpdate update, float rate);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(char *data, char *config);

static __inline__ unsigned char IsNewest(GCSENEMY_Motor *motor, MotorUpdate update)
{
    if (motor->count == 0)
        return 0;
    return motor->slot[(motor->first + motor->count - 1) % 3].update == update;
}

static __inline__ void Clear(float *v)
{
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}

void GCSLANCER_IdleStateEnter__FPv(GCSLANCER_Actor *self)
{
    GCSLANCER_Config *config = self->config;

    self->time = config->idleTime + config->idleTimeRandom * (float)rand();
    if (!IsNewest(&self->motor, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf))
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
            GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
                &self->motor, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f)),
            config->hoverMotor);
    self->unk_29C = 0;
    Clear(self->unk_10);
    self->unk_1C = self->pos;
    self->unk_0C = 0;
}

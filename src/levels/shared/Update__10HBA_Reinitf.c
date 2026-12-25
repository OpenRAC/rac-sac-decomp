/* Update__10HBA_Reinitf -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the henchbot back to the direction it had when the level started.
 * The time step is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct BotParams {
    char pad_00[0x8];
    float turnAngle;            /* 0x08 */
    float turnSpeed;            /* 0x0C */
} BotParams;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x54 - 0x40];
    BotParams *params;          /* 0x54 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct HBA_Reinit {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} HBA_Reinit;

typedef struct SpringParams SpringParams;

extern const SpringParams D_L04_002CD114;
extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *angle, float *speed,
    const VEC3 *direction, const SpringParams *spring);

void Update__10HBA_Reinitf(HBA_Reinit *self, float dt)
{
    Moby *moby = self->machine->moby;
    BotParams *params = moby->params;
    MATRIX4 *start = LEVEL_GetBackupMobyMatrix__FPC4Moby(moby);

    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->matrix, &params->turnAngle, &params->turnSpeed,
        (const VEC3 *)&start->forward, &D_L04_002CD114);
}

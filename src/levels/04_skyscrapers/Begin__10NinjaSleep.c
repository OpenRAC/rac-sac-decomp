/* Begin__10NinjaSleep -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the sleeping effect a little above the ninja, turned to face the other
 * way, then starts the common idle state.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                             /* 0x0C */
    Moby *actor;                            /* 0x10 */
} StateMachine;

typedef struct Zzz_Config Zzz_Config;

typedef struct SleepData {
    void *effect;                           /* 0x00 */
} SleepData;

typedef struct NinjaSleep {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaSleep;

extern const Zzz_Config D_L04_002CE410;
extern void *Zzz_CreateGroup__FPC7MATRIX4PC10Zzz_ConfigUi(const MATRIX4 *matrix, const Zzz_Config *config, unsigned int count);
extern void Begin__9AlertIdle(NinjaSleep *self);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

void Begin__10NinjaSleep(NinjaSleep *self)
{
    SleepData *data = self->machine->data;
    MATRIX4 matrix;

    CopyMatrix(&matrix, &self->machine->actor->matrix);
    matrix.row[2].x = -matrix.row[2].x;
    matrix.row[2].y = -matrix.row[2].y;
    matrix.row[2].z = -matrix.row[2].z;
    matrix.row[0].x = -matrix.row[0].x;
    matrix.row[0].y = -matrix.row[0].y;
    matrix.row[0].z = -matrix.row[0].z;
    matrix.row[3].y += 0.7f;
    data->effect = Zzz_CreateGroup__FPC7MATRIX4PC10Zzz_ConfigUi(&matrix, &D_L04_002CE410, 3);
    Begin__9AlertIdle(self);
}

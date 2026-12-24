/* FireProjectile__23SpiderBot_FireLaserShotPC4VEC3 -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the laser at one end of its sweep: finds the point it reaches on the
 * floor, starts its three lines, keeps the gun's bone matrix and changes the
 * charging sound for the firing one.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct LaserData {
    char pad_000[8];
    unsigned int flags;             /* 0x008 */
    char pad_00C[0x14];
    Line_Group beam[3];             /* 0x020 */
    float angle;                    /* 0x140 */
    float turnSpeed;                /* 0x144 */
    unsigned char firing;           /* 0x148 */
    MATRIX4 gunMatrix;              /* 0x14C */
    VEC4 start;                     /* 0x18C */
    VEC4 end;                       /* 0x19C */
    float emitEnd;                  /* 0x1AC */
    float emitStart;                /* 0x1B0 */
} LaserData;

typedef struct SpiderBotState {
    char pad_000[0x464];
    unsigned int chargeSound;       /* 0x464 */
} SpiderBotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    SpiderBotState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    LaserData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Line_Params Line_Params;

typedef struct FireParams {
    char pad_00[0xC];
    float maxRange;                 /* 0x0C */
} FireParams;

typedef struct LaserParams {
    int unk_00;                     /* 0x00 */
    float maxAngle;                 /* 0x04 */
} LaserParams;

typedef struct SpiderBot_FireLaserShot {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0xC];
    const FireParams *params;       /* 0x14 */
    char pad_18[8];
    const LaserParams *laser;       /* 0x20 */
} SpiderBot_FireLaserShot;

extern const VEC3 G_AtVector;
extern int D_L03_002951B4;
extern int D_L03_002951B8;
extern Line_Params D_L03_002D5BB8;
extern Line_Params D_L03_002D5BD0;
extern Line_Params D_L03_002D5BE8;
extern SOUND_ASSET_HANDLE D_L03_003D7E00;

extern float sqrtf(float x);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(void *out, const void *v, float angle);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(void *out, const void *m, const void *v);
extern int GU_ClampToFloor__FP4VEC3fPfb(void *position, float height, float *floor, int snap);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *lines, int system, const void *start, const void *end, const Line_Params *params);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int flag, float range, unsigned char channel, int loop);

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length = Length(v);
    float scale = 1.0f / length;

    Scale(v, v, scale);
}

void FireProjectile__23SpiderBot_FireLaserShotPC4VEC3(SpiderBot_FireLaserShot *self, const VEC3 *position)
{
    Moby *moby = self->machine->moby;
    LaserData *data = self->machine->data;
    SpiderBotState *state = moby->state;
    VEC3 direction;

    data->firing = 1;
    data->angle = -self->laser->maxAngle;
    data->turnSpeed = 0.0f;
    Copy(&data->start, position);
    Scale(&direction, &G_AtVector, self->params->maxRange);
    direction.y -= data->start.y;
    Normalize(&direction);
    Scale((VEC3 *)&data->end, &direction, self->params->maxRange);
    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&data->end, &data->end, data->angle);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&data->end, moby, &data->end);
    GU_ClampToFloor__FP4VEC3fPfb(&data->end, 4.0f, 0, 1);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&data->beam[0], D_L03_002951B4, &data->start, &data->end, &D_L03_002D5BB8);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&data->beam[1], D_L03_002951B4, &data->start, &data->end, &D_L03_002D5BD0);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&data->beam[2], D_L03_002951B8, &data->start, &data->end, &D_L03_002D5BE8);
    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &data->gunMatrix, 0x17);
    MOBY_StopSound__FUi(state->chargeSound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003D7E00, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

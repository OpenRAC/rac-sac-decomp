/* GCP_Reset__FP16GiantClankPlayer -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the animation, state, camera and motion of the giant Clank player
 * and registers its moby as an enemy target.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;           /* 0x20 */
} Moby;

typedef struct YawMotion {
    float current;          /* 0x00 */
    float speed;            /* 0x04 */
    float goal;             /* 0x08 */
} YawMotion;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
    char pad_264[0x40];
    int targetId;           /* 0x2A4 */
    char pad_2A8[0x80C];
    MATRIX3 basis;          /* 0xAB4 */
    float startYaw;         /* 0xAD8 */
    char pad_ADC[0x74];
    VEC2 walk;              /* 0xB50 */
    float walkSpeed;        /* 0xB58 */
    VEC2 walkGoal;          /* 0xB5C */
    YawMotion yaw;          /* 0xB64 */
    char pad_B70[0x1C];
    VEC3 push;              /* 0xB8C */
    char pad_B98[0xC];
    float unk_BA4;
    float pushSpeed;        /* 0xBA8 */
    float unk_BAC;
} GiantClankPlayer;

extern unsigned char D_L05_002032DC;
extern const VEC3 G_ZeroVector;

extern void *memset(void *dst, int value, unsigned int size);
extern void GCP_AnimReset__FP16GiantClankPlayer(GiantClankPlayer *self);
extern void GCP_StateReset__FP16GiantClankPlayer(GiantClankPlayer *self);
extern void CAMDRIVER_CalcGoalBasisMatrix__FP7MATRIX3(MATRIX3 *basis);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(const GiantClankPlayer *self, const VEC3 *direction);
extern void GCP_CutCamera__FP4Moby(Moby *moby);
extern void GCP_RestoreDefaultMotionParameters__FP16GiantClankPlayer(GiantClankPlayer *self);
extern int ENEMYTARGET_AddTarget__FP4Moby(Moby *moby);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ResetYaw(YawMotion *motion, float yaw)
{
    motion->goal = yaw;
    motion->current = yaw;
    motion->speed = 0.0f;
}

void GCP_Reset__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    VEC2 zero;

    GCP_AnimReset__FP16GiantClankPlayer(self);
    GCP_StateReset__FP16GiantClankPlayer(self);
    D_L05_002032DC = 1;
    CAMDRIVER_CalcGoalBasisMatrix__FP7MATRIX3(&self->basis);
    self->startYaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(self, &self->moby->forward);
    CopyVec3(&self->push, &G_ZeroVector);
    self->unk_BA4 = 0.0f;
    self->pushSpeed = 0.0f;
    self->unk_BAC = 1000.0f;
    GCP_CutCamera__FP4Moby(self->moby);
    GCP_RestoreDefaultMotionParameters__FP16GiantClankPlayer(self);
    memset(&zero, 0, sizeof(zero));
    self->walkGoal = zero;
    self->walk = self->walkGoal;
    self->walkSpeed = 0.0f;
    ResetYaw(&self->yaw, self->startYaw);
    self->targetId = ENEMYTARGET_AddTarget__FP4Moby(self->moby);
}

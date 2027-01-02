/* BOLTCRANK_UpdateSubstates__FP7RATCHET -- 1848 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the current step of turning a bolt crank: walking up to it, waiting
 * for the stick, turning around it with the bolt, and finishing. Also keeps
 * the fraction of the turn that is done.
 *
 * The retail code tests twice whether the camera has been updated, once to choose
 * the matrix and once more to fetch it, and its jump table has an entry for the
 * empty substate 3; both are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Matrix {
    VEC4 row[4];
} Matrix;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;           /* 0x30 */
} MobyType;

typedef struct Moby {
    Matrix matrix;             /* 0x00 */
    MobyType *type;            /* 0x40 */
} Moby;

typedef struct EasedValue {
    float value;               /* 0x00 */
    float target;              /* 0x04 */
    float speed;               /* 0x08 */
    float accel;               /* 0x0C */
    float decel;               /* 0x10 */
    float maxSpeed;            /* 0x14 */
} EasedValue;

typedef struct PadInput {
    char pad_00[0x18];
    unsigned int pressed;      /* 0x18 */
} PadInput;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC3 pos;                  /* 0x030 */
    char pad_03C[0x44];
    PadInput pad;              /* 0x080 */
    char pad_09C[0x5C];
    VEC4 forward;              /* 0x0F8 */
    VEC4 targetForward;        /* 0x108 */
    char pad_118[0x10];
    float unk_128;             /* 0x128 */
    char pad_12C[0x08];
    EasedValue forwardGain;    /* 0x134 */
    char pad_14C[0x18];
    float unk_164;             /* 0x164 */
    char pad_168[0xF8];
    Moby *moby;                /* 0x260 */
    char pad_264[0x158];
    int anim;                  /* 0x3BC */
    char pad_3C0[0x6F6];
    short nextState;           /* 0xAB6 */
    char pad_AB8[0x02];
    unsigned short substate;   /* 0xABA */
    char pad_ABC[0x98];
    int nextSubstate;          /* 0xB54 */
    Moby *boltcrankMoby;       /* 0xB58 */
    char pad_B5C[0x0C];
    unsigned int circleHoldTime; /* 0xB68 */
    VEC3 startPos;             /* 0xB6C */
    char pad_B78[0x04];
    float turnTime;            /* 0xB7C */
    float progress;            /* 0xB80 */
} RATCHET;

extern const VEC3 G_UpVector;
extern unsigned char g_cam_HasBeenUpdated;
extern Matrix g_cam_worldMat;
extern const Matrix g_identityMatrix;
extern float g_boltcrank_ratchet_dist;
extern float g_boltcrank_turn_rate;
extern float g_boltcrank_fully_turned_time;
extern float g_boltcrank_almost_turned_time;

extern float sqrtf(float x);
extern void PLAYER_SetForwardSpring__FP6PLAYERfff(RATCHET *self, float x, float y, float z);
extern int BOLTCRANK_TestEnterState__FP7RATCHET(RATCHET *self);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void PLAYER_SlerpForwardGainDamp__FP6PLAYER(RATCHET *self);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern int BOLTCRANK_CheckPadActions__FP7RATCHETUi(RATCHET *self, unsigned int pressed);
extern float BOLTCRANK_GetDirection__FP7RATCHET(RATCHET *self);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(Matrix *out, float x, float y, float z, float angle);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const Matrix *m, const VEC4 *v);
extern void BoltCrankBolt_Completed__FP4Mobyb(Moby *moby, int completed);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void NormalizeTo(VEC3 *out, const VEC3 *v)
{
    float lengthSq = Dot(v, v);
    float inv;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    Scale(out, v, inv);
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = Dot(v, v);
    float inv;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float s = length / sqrtf(Dot(v, v));

    Scale(out, v, s);
}

static __inline__ const Matrix *GetUpdatedCamera(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ const Matrix *GetCamera(void)
{
    const Matrix *camera;

    if (GetUpdatedCamera() != 0) {
        camera = GetUpdatedCamera();
    } else {
        camera = &g_identityMatrix;
    }
    return camera;
}

static __inline__ float ToRadians(float degrees)
{
    return degrees * 3.14159274f / 180.0f;
}

static __inline__ void StepToCrank(RATCHET *self)
{
    VEC3 toBolt;
    VEC3 forward;
    VEC3 offset;
    VEC3 target;
    float duration;
    float t;
    float x, y, z;

    Subtract(&toBolt, (VEC3 *)&self->boltcrankMoby->matrix.row[3], &self->pos);
    Cross(&forward, &toBolt, &G_UpVector);
    NormalizeTo((VEC3 *)&self->targetForward, &forward);
    SetLength(&offset, &toBolt, g_boltcrank_ratchet_dist);
    Subtract(&target, (VEC3 *)&self->boltcrankMoby->matrix.row[3], &offset);

    duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(self->moby, self->anim);
    t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
    t = t / duration;
    if (t > 1.0f) {
        t = 1.0f;
    }
    x = (target.x - self->startPos.x) * t + self->startPos.x;
    y = (target.y - self->startPos.y) * t + self->startPos.y;
    z = (target.z - self->startPos.z) * t + self->startPos.z;
    self->pos.x = x;
    self->pos.y = y;
    self->pos.z = z;

    self->unk_128 = 0.15f;
    self->unk_164 = 1.0f;
    self->forwardGain.target = 0.05f;
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
    GU_AccelDescel__FPffT0fff(&self->forwardGain.value, self->forwardGain.target, &self->forwardGain.speed,
                              self->forwardGain.accel, self->forwardGain.decel, self->forwardGain.maxSpeed);
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
        self->nextSubstate = 2;
    }
}

void BOLTCRANK_UpdateSubstates__FP7RATCHET(RATCHET *self)
{
    PadInput *pad = &self->pad;

    PLAYER_SetForwardSpring__FP6PLAYERfff(self, 0.1f, 0.2f, 10000.0f);
    if (self->boltcrankMoby == 0 && !BOLTCRANK_TestEnterState__FP7RATCHET(self)) {
        return;
    }

    switch (self->substate) {
    case 1:
        StepToCrank(self);
        break;
    case 2:
        if (BOLTCRANK_CheckPadActions__FP7RATCHETUi(self, pad->pressed)) {
            break;
        }
        BOLTCRANK_GetDirection__FP7RATCHET(self);
        if (self->circleHoldTime) {
            self->nextSubstate = 4;
        }
        break;
    case 3:
        break;
    case 4: {
        Matrix rotation;
        VEC3 right;
        VEC3 offset;

        if (BOLTCRANK_CheckPadActions__FP7RATCHETUi(self, pad->pressed)) {
            break;
        }
        VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&rotation, G_UpVector.x, G_UpVector.y, G_UpVector.z,
                                                 ToRadians(g_boltcrank_turn_rate));
        self->turnTime += 1.0f / 25.0f;
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&self->targetForward, &rotation, &self->forward);
        self->unk_164 = 1.0f;
        self->forwardGain.target = 0.05f;
        PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
        GU_AccelDescel__FPffT0fff(&self->forwardGain.value, self->forwardGain.target, &self->forwardGain.speed,
                                  self->forwardGain.accel, self->forwardGain.decel, self->forwardGain.maxSpeed);

        Cross(&right, &G_UpVector, (VEC3 *)&self->forward);
        Normalize(&right);
        Scale(&offset, &right, g_boltcrank_ratchet_dist);
        Subtract(&self->pos, (VEC3 *)&self->boltcrankMoby->matrix.row[3], &offset);
        Copy((VEC3 *)&self->boltcrankMoby->matrix.row[2], (VEC3 *)&self->forward);
        Copy((VEC3 *)&self->boltcrankMoby->matrix.row[1], &G_UpVector);
        Copy((VEC3 *)&self->boltcrankMoby->matrix.row[0], &right);

        BOLTCRANK_GetDirection__FP7RATCHET(self);
        if (!self->circleHoldTime) {
            self->nextSubstate = 2;
        } else if (self->turnTime > g_boltcrank_fully_turned_time) {
            self->nextSubstate = 5;
            self->progress = 1.0f;
            return;
        } else if (self->turnTime > g_boltcrank_almost_turned_time) {
            if (Dot((VEC3 *)&self->forward, (VEC3 *)&GetCamera()->row[2]) < 0.0f) {
                self->turnTime -= 1.0f / 25.0f;
            }
        }
        break;
    }
    case 5:
        self->nextState = 0;
        if (self->boltcrankMoby->type->id == 0x8EFF9FA6) {
            BoltCrankBolt_Completed__FP4Mobyb(self->boltcrankMoby, 0);
        }
        self->progress = 1.0f;
        return;
    }
    self->progress = self->turnTime / g_boltcrank_fully_turned_time;
}

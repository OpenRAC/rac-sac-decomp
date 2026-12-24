/* SentryTurret02_ModifyJointsCallback__FP4Moby -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tilts the head of a sentry turret towards its target while it aims or fires,
 * and back to level otherwise.
 *
 * As in the original code, the scaled height of the direction is stored and then
 * replaced by the height difference before it is read.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

typedef struct State { char pad_00[0xC]; } State;

typedef struct ANIM_Manipulator {
    char pad_00[0x14];
    QUAT rotation;                  /* 0x14 */
    char pad_24[0x10];
} ANIM_Manipulator;

typedef struct SentryTurret02Content {
    char pad_00[0x14];
    State *current;                 /* 0x14 */
    char pad_18[0xC];
    State idle;                     /* 0x24 */
    char pad_30[8];
    State fire;                     /* 0x38 */
    char pad_44[0x34];
    State aim;                      /* 0x78 */
    ANIM_Manipulator yaw;           /* 0x84 */
    ANIM_Manipulator pitch;         /* 0xB8 */
    float angle;                    /* 0xEC */
    float speed;                    /* 0xF0 */
} SentryTurret02Content;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    SentryTurret02Content *content; /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int target;            /* 0x2A4 */
} PLAYER;

typedef struct TiltParams {
    float accel;                    /* 0x00 */
    float decel;                    /* 0x04 */
    float maxSpeed;                 /* 0x08 */
} TiltParams;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern TiltParams D_L04_002CE6B8;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern float sqrtf(float x);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int absolute);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel,
                                      float decel, float maxSpeed);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float angle, const VEC3 *axis);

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

static __inline__ float LengthXZ(const VEC3 *v)
{
    float lengthSq = v->x * v->x + v->z * v->z;

    return sqrtf(lengthSq);
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 1.0f / 1048576.0f)) {
        float length = sqrtf(lengthSq);
        float inv = 1.0f / length;

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void CopyQuat(QUAT *out, const QUAT *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void SentryTurret02_ModifyJointsCallback__FP4Moby(Moby *self)
{
    SentryTurret02Content *content = self->content;
    VEC3 target;
    float angle;
    State *current;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(g_pActivePlayer->target, &target);
    current = content->current;
    angle = 0.0f;
    if (current == &content->aim || current == &content->fire) {
        VEC3 direction;
        float drop = self->pos.y - target.y;

        Subtract(&direction, &target, &self->pos);
        Scale(&direction, &self->up, LengthXZ(&direction));
        direction.y = drop;
        Normalize(&direction);
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->up, &direction, 1);
        if (drop < 0.0f)
            angle = -angle;
    }
    GU_AccelDescel__FPffT0fff(&content->angle, angle, &content->speed, D_L04_002CE6B8.accel,
                              D_L04_002CE6B8.decel, D_L04_002CE6B8.maxSpeed);
    if (current != &content->idle) {
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&content->pitch.rotation, content->angle,
                                                   &G_UpVector);
        CopyQuat(&content->yaw.rotation, &content->pitch.rotation);
    }
}

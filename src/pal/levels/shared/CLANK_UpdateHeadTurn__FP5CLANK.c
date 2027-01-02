/* CLANK_UpdateHeadTurn__FP5CLANK -- 1060 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns Clank's head smoothly towards the interesting object in front of him,
 * or back to straight ahead when there is none, and builds the head rotation.
 * The camera matrix is asked for twice, for the null test and for the value: the retail
 * code itself makes both tests of the camera flag.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 right, up, fwd, pos; } MATRIX4;
typedef struct { float x, y, z, w; } QUAT;

typedef struct InterestTarget {
    const MATRIX4 *matrix;                  /* 0x00 */
    VEC3 offset;                            /* 0x04 */
} InterestTarget;

typedef struct CLANK {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x224];
    unsigned int unk_264_0 : 20;            /* 0x264 */
    unsigned int lookWithCamera : 1;
    unsigned int unk_264_21 : 11;
    char pad_268[0xDC];
    int state;                              /* 0x344 */
    char pad_348[0x6C];
    void *unk_3B4;                          /* 0x3B4 */
    char pad_3B8[0xD74];
    QUAT headRotation;                      /* 0x112C */
    char pad_113C[0x10];
    float headAngle;                        /* 0x114C */
    float headAngleSpeed;                   /* 0x1150 */
    char pad_1154[0x9C];
    unsigned int unk_11F0_0 : 1;            /* 0x11F0 */
    unsigned int canLookAround : 1;
    unsigned int unk_11F0_2 : 30;
} CLANK;

extern const VEC3 G_AtVector;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float angle, const VEC3 *axis);
extern const InterestTarget *CLANK_GetInterestingObjectTarget__FP5CLANKPC4VEC3(CLANK *self, const VEC3 *dir);

static __inline__ int IsControlled(const CLANK *self)
{
    return self->unk_3B4 != 0 && self->state != 0xE;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetXZ(VEC3 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static __inline__ void NormalizeFlat(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->z * v->z;

    if (lengthSq < 9.536743e-07f) {
        SetXZ(v, fallback->x, fallback->z);
    } else {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        SetXZ(v, scale * v->x, scale * v->z);
    }
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float CrossY(const VEC3 *a, const VEC3 *b)
{
    return a->z * b->x - a->x * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float AngleBetween(float crossLength, const VEC3 *from, const VEC3 *to)
{
    return atan2f(crossLength, Dot(from, to));
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* Critically damped spring towards an angle; decay is exp(-rate). */
static __inline__ void SpringAngle(float *angle, float *speed, float goal, float rate, float decay)
{
    float offset = WrapAngle(*angle - goal);
    float moved = (*speed + offset * rate) * decay;

    offset = moved + offset * decay;
    *speed = moved - offset * rate;
    *angle = WrapAngle(offset + goal);
}

void CLANK_UpdateHeadTurn__FP5CLANK(CLANK *self)
{
    const InterestTarget *target = 0;
    VEC3 dir;
    float goal;

    if (self->canLookAround) {
        CopyVec3(&dir, &self->matrix.fwd);
        if (IsControlled(self) && self->lookWithCamera) {
            const MATRIX4 *camera;

            if (GetCameraMatrix() != 0) {
                camera = GetCameraMatrix();
            } else {
                camera = &g_identityMatrix;
            }
            dir.x = camera->fwd.x;
            dir.z = camera->fwd.z;
            dir.y = 0.0f;
            NormalizeFlat(&dir, &G_AtVector);
        }
        target = CLANK_GetInterestingObjectTarget__FP5CLANKPC4VEC3(self, &dir);
    }
    goal = 0.0f;
    if (target != 0) {
        VEC3 toTarget;
        VEC3 cross;
        float angle;
        float low, high;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&toTarget, target->matrix, &target->offset);
        toTarget.y = 0.0f;
        toTarget.x -= self->matrix.pos.x;
        toTarget.z -= self->matrix.pos.z;
        Cross(&cross, &dir, &toTarget);
        angle = AngleBetween(Length(&cross), &dir, &toTarget);
        if (CrossY(&dir, &toTarget) < 0.0f) {
            angle = -angle;
        }
        low = -1.308997f;
        high = 1.308997f;
        goal = *Clamp(&angle, &low, &high);
    }
    SpringAngle(&self->headAngle, &self->headAngleSpeed, goal, 18.0f * (1.0f / 25.0f), 0.548812f);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&self->headRotation, self->headAngle, &G_AtVector);
}

/* ModifyJointsCallback__24ExpatGuardState_EngagingP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stands the guard upright and turns its aim towards the target while it takes aim or
 * fires.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct GuardData {
    char pad_00[0xD8];
    QUAT aimTarget;                 /* 0xD8 */
} GuardData;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    VEC3 *target;                   /* 0x0C */
} StateMachine;

typedef struct ExpatGuardState_Engaging {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x1C];
    unsigned int substate;          /* 0x24 */
} ExpatGuardState_Engaging;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(Moby *moby, QUAT *aim, VEC3 *target);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f))
        Scale(v, 1.0f / sqrtf(square));
}

void ModifyJointsCallback__24ExpatGuardState_EngagingP4Moby(ExpatGuardState_Engaging *self, Moby *moby)
{
    GuardData *data = moby->data;

    if (self->substate == 9 || self->substate == 10) {
        Cross(&moby->right, &G_UpVector, (const VEC3 *)&moby->forward);
        moby->right.w = 0.0f;
        Normalize(&moby->right);
        Cross(&moby->up, (const VEC3 *)&moby->forward, (const VEC3 *)&moby->right);
        moby->up.w = 0.0f;
        ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(moby, &data->aimTarget, self->machine->target);
    }
}

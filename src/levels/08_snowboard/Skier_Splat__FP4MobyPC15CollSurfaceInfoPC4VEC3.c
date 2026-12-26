/* Skier_Splat__FP4MobyPC15CollSurfaceInfoPC4VEC3 -- 1060 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a skier crash into something: he stops shooting, leaves the vehicle grid and goes quiet. A
 * crash into a tree leaves him hanging on it, any other crash plays the animation that fits the
 * side he was hit on.
 *
 * TurnLeft stores the up vector that it was given. Both calls give it the skier's own one, so no
 * instruction is left of the copy; without it the up vector is not kept over the call as in the
 * retail code.
 *
 * As in the retail code, the direction of his left side on the ground is stored and never read back.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;
    VEC4 up;
    VEC4 forward;
    VEC4 pos;
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;
} MobyType;

typedef struct ANIM_BlendInfo {
    int data[4];
} ANIM_BlendInfo;

typedef struct ANIM_Instance {
    char pad_00[0x10];
    ANIM_BlendInfo blend;
} ANIM_Instance;

typedef struct SkierState {
    char pad_00[0xA0];
    int bodyAnim;
    int riderAnim;
    ANIM_Instance *rider;
    char pad_AC[0x48];
    VEC4 torso;
    char pad_104[0x58];
    int chargeEffect[10];
    char pad_184[0x40];
    unsigned int sound;
} SkierState;

typedef struct Moby {
    MATRIX4 matrix;
    MobyType *type;
    unsigned char form;
    unsigned char mode;
    unsigned char phase;
    char pad_47[0x11];
    SkierState *state;
    char pad_5C[8];
    unsigned int flags;
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;
    float unk_0C;
    Moby *moby;
    int type;
} CollSurfaceInfo;

extern const VEC4 D_L08_003218E8;

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char restart, unsigned char loop, float time);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(ANIM_BlendInfo *blend, int on, float time);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *group);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void VehicleEnemy_RemoveFromGrid__FP4Moby(Moby *moby);
extern int VehicleObstacle_IsTree__FPC4Moby(const Moby *moby);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *look, const VEC3 *upHint, const VEC3 *leftHint);
extern void VEC_LookLeftUpAt__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *forward, const VEC3 *look, const VEC3 *upHint, const VEC3 *forwardHint);

#define LEFT(moby) ((VEC3 *)&(moby)->matrix.left)
#define UP(moby) ((VEC3 *)&(moby)->matrix.up)
#define FORWARD(moby) ((VEC3 *)&(moby)->matrix.forward)
#define POS(moby) ((VEC3 *)&(moby)->matrix.pos)

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* The direction of a vector on the ground. */
static __inline__ void NormalizeXZ(VEC2 *out, const VEC3 *v)
{
    float length = Sqrt(v->x * v->x + v->z * v->z);
    float inverse = 1.0f / length;

    out->x = inverse * v->x;
    out->y = inverse * v->z;
}

static __inline__ int IsRiderAnim(const SkierState *state, int anim)
{
    return state->riderAnim == anim;
}

static __inline__ void StopRiderAnim(SkierState *state)
{
    if (!IsRiderAnim(state, 20)) {
        ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(&state->rider->blend, 1, 0.15f);
        state->riderAnim = 20;
    }
}

static __inline__ void StopFire(Moby *moby)
{
    SkierState *state = moby->state;

    StopRiderAnim(state);
    moby->phase = 0;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(&state->chargeEffect)) {
        PAR_DestroyGroup__FP9PAR_Group(&state->chargeEffect);
    }
    state->torso = D_L08_003218E8;
}

static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    moby->state->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

/* Turns the object so that it looks along a direction. */
static __inline__ void TurnForward(Moby *moby, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(LEFT(moby), UP(moby), forward, UP(moby), LEFT(moby));
    Copy(FORWARD(moby), forward);
}

/* Turns the object so that it looks against a direction. */
static __inline__ void TurnForwardAgainst(Moby *moby, const VEC3 *direction)
{
    VEC3 forward;

    Negate(&forward, direction);
    TurnForward(moby, &forward);
}

/* Turns the object so that its left side points along a direction, and gives it the up vector. */
static __inline__ void TurnLeft(Moby *moby, const VEC3 *left, const VEC3 *up)
{
    VEC_LookLeftUpAt__FP4VEC3T0PC4VEC3N22(UP(moby), FORWARD(moby), left, up, FORWARD(moby));
    Copy(UP(moby), up);
}

void Skier_Splat__FP4MobyPC15CollSurfaceInfoPC4VEC3(Moby *moby, const CollSurfaceInfo *hit, const VEC3 *point)
{
    SkierState *state = moby->state;

    moby->mode = 2;
    StopFire(moby);
    moby->flags |= 8;
    VehicleEnemy_RemoveFromGrid__FP4Moby(moby);
    MOBY_StopSound__FUi(state->sound);

    if (hit->type == 2 && hit->moby->type->id == 0xC469A500 && VehicleObstacle_IsTree__FPC4Moby(hit->moby)) {
        AddScaled(POS(moby), point, &hit->normal, 0.7f);
        TurnForwardAgainst(moby, &hit->normal);
        SetBodyAnim(moby, 2);
    } else {
        VEC2 side;
        VEC3 direction;
        float dot;

        AddScaled(POS(moby), point, &hit->normal, 0.1f);
        NormalizeXZ(&side, LEFT(moby));
        dot = side.x * hit->normal.x + side.y * hit->normal.z;
        if (dot >= 0.70710677f) {
            TurnLeft(moby, &hit->normal, UP(moby));
            SetBodyAnim(moby, 0x13);
        } else if (dot <= -0.70710677f) {
            Negate(&direction, &hit->normal);
            TurnLeft(moby, &direction, UP(moby));
            SetBodyAnim(moby, 0x12);
        } else {
            Negate(&direction, &hit->normal);
            TurnForward(moby, &direction);
            SetBodyAnim(moby, 0x11);
        }
    }
}

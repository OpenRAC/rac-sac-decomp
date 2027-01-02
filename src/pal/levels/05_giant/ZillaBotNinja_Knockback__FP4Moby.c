/* ZillaBotNinja_Knockback__FP4Moby -- 672 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Knocks the ninja away from the player. When another ninja stands near enough in
 * that direction, it is thrown at the nearest one and higher. The w of the direction
 * is never set, although the called function copies it.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Launch {
    char pad_00[0x24];
} Launch;

typedef struct NinjaState {
    char pad_00[0x54];
    Launch launch;                  /* 0x54 */
    unsigned char slot;             /* 0x78 */
} NinjaState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    NinjaState *state;              /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct ChaseSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[0x4];
} ChaseSlot;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ChaseSlot *slots;               /* 0x58 */
} ControllerMoby;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern MobyType *D_L05_00203870;
extern ControllerMoby *D_L05_0020386C;
extern float sqrtf(float x);
extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(
    Launch *launch, const MATRIX4 *mtx, float speed, float lift, const VEC4 *from,
    const VEC4 *direction, Moby *moby);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, unsigned int slot);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* out = a - b on the ground. */
static __inline__ void SubtractXZ(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Scales a vector of known squared length to a new length. */
static __inline__ void SetLength(VEC2 *v, float len2, float length)
{
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(len2);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static __inline__ ChaseSlot *GetSlot(ControllerMoby *controller, unsigned int slot)
{
    return &controller->slots[slot];
}

static __inline__ int IsChasing(ControllerMoby *controller, unsigned int slot)
{
    return GetSlot(controller, slot)->flags & 1;
}

void ZillaBotNinja_Knockback__FP4Moby(Moby *self)
{
    NinjaState *state = self->state;
    VEC4 direction;
    VEC2 bestOffset;
    float lift = 10.0f * (1.0f / 25.0f);
    float bestDistance = 10000.0f;
    Moby *best = 0;
    Moby *other;
    Moby *end;

    Copy(&direction, &g_pActivePlayer->matrix.forward);
    other = D_L05_00203870->mobys;
    end = other + D_L05_00203870->numMobys;
    for (; other != end; other++) {
        if (other->flags & 1) {
            VEC2 offset;
            float distance;

            SubtractXZ(&offset, &other->matrix.pos, &self->matrix.pos);
            distance = offset.x * offset.x + offset.y * offset.y;
            if (distance >= 2025.0f)
                continue;
            if (distance > bestDistance)
                continue;
            SetLength(&offset, distance, 1.0f);
            if (offset.x * direction.x + offset.y * direction.z >= 0.8f) {
                bestOffset.x = offset.x;
                bestOffset.y = offset.y;
                bestDistance = distance;
                best = other;
            }
        }
    }
    if (best != 0) {
        direction.x = bestOffset.x;
        direction.z = bestOffset.y;
        lift = 17.0f * (1.0f / 25.0f);
    }
    Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(&state->launch, &self->matrix, 70.0f * (1.0f / 25.0f), lift, 0, &direction, 0);
    if (IsChasing(D_L05_0020386C, state->slot)) {
        EnemyController_StopChase__FP4MobyUi(D_L05_0020386C, state->slot);
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 16, 0.125f, 0, 1, 0.0f);
    self->mode = 6;
}

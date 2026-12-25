/* ZillaBot_SetupRelocatePos__FP4Moby -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses where the robot walks to for its next attack: beside a standing building, to
 * the mega beam position or to a point of the current stage. The middle point of the
 * curved path is pushed away from the player by a random distance.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct Trigger;
struct Moby;

typedef struct ZillaBotParams {
    struct Trigger *relocateAreas[2];   /* 0x00 */
} ZillaBotParams;

typedef struct ZillaBotState {
    char pad_000[0x124];
    VEC2 pathStart;                 /* 0x124 */
    VEC2 pathEnd;                   /* 0x12C */
    VEC3 pathMiddle;                /* 0x134 */
    char pad_140[0x40];
    struct Moby *building;          /* 0x180 */
    char pad_184[0x18];
    unsigned char stage;            /* 0x19C */
    char pad_19D[0xA];
    unsigned char nextAttack;       /* 0x1A7 */
} ZillaBotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    ZillaBotParams *params;                   /* 0x54 */
    ZillaBotState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const VEC2 D_L05_00238F10;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void ZillaBot_GetMegaBeamAttackPos__FP4MobyP4VEC2(Moby *self, VEC2 *out);
extern void GU_GetRelocatePos__H2Z4VEC4Z4VEC2_PCX01PX11ffP7TriggerUi_v(const VEC4 *pos, VEC2 *out, float minDistance, float maxDistance, struct Trigger *area, unsigned int tries);
extern float sqrtf(float x);
extern int rand(void);

/* The factor that gives a vector of a known squared length a new length. */
static __inline__ float ScaleToLength(float length, float lengthSq)
{
    return length / sqrtf(lengthSq);
}

static __inline__ void Normalize2(VEC2 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        lengthSq = ScaleToLength(1.0f, lengthSq);
        v->x = lengthSq * v->x;
        v->y = lengthSq * v->y;
    }
}

static __inline__ float RandomRange(float min, float range)
{
    return (float)rand() * 4.65661287e-10f * range + min;
}

static __inline__ void FlatCopy(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void FlatSetScaled(VEC2 *out, const VEC4 *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->z + axis->z * scale;
}

static __inline__ void FlatAddScaled(VEC2 *out, const VEC4 *axis, float scale)
{
    out->x += axis->x * scale;
    out->y += axis->z * scale;
}

static __inline__ void Middle(VEC3 *out, const VEC2 *start, const VEC2 *end)
{
    out->x = end->x - start->x;
    out->z = end->y - start->y;
    out->x = start->x + out->x * 0.5f;
    out->z = start->y + out->z * 0.5f;
}

static __inline__ void PushFrom(VEC3 *point, const VEC4 *from)
{
    VEC2 away;
    float distance;

    away.x = point->x - from->x;
    away.y = point->z - from->z;
    Normalize2(&away);
    distance = RandomRange(30.0f, 30.0f);
    point->x += away.x * distance;
    point->z += away.y * distance;
}

void ZillaBot_SetupRelocatePos__FP4Moby(Moby *self)
{
    ZillaBotState *state = self->state;
    ZillaBotParams *params = self->params;

    FlatCopy(&state->pathStart, &self->matrix.pos);
    if (state->nextAttack == 11) {
        MobyType *type = MOBY_GetType__FUi(0x8DB289E4);
        Moby *building;
        Moby *end = type->mobys + type->numMobys;

        for (building = type->mobys; building != end; building++) {
            if ((building->flags & 1) && building->mode == 0) {
                FlatSetScaled(&state->pathEnd, &building->matrix.pos, &building->matrix.right, D_L05_00238F10.x);
                FlatAddScaled(&state->pathEnd, &building->matrix.forward, D_L05_00238F10.y);
                state->building = building;
                break;
            }
        }
    } else if (state->nextAttack == 9) {
        ZillaBot_GetMegaBeamAttackPos__FP4MobyP4VEC2(self, &state->pathEnd);
    } else {
        GU_GetRelocatePos__H2Z4VEC4Z4VEC2_PCX01PX11ffP7TriggerUi_v(
            &self->matrix.pos, &state->pathEnd, 20.0f, 30.0f, params->relocateAreas[state->stage], 5);
    }
    Middle(&state->pathMiddle, &state->pathStart, &state->pathEnd);
    PushFrom(&state->pathMiddle, &g_pActivePlayer.player->matrix.pos);
    self->phase = 3;
    self->timer = 0.0f;
}

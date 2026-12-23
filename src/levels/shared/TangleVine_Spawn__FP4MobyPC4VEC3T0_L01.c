/* TangleVine_Spawn__FP4MobyPC4VEC3T0 -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a vine at a position for a target that is still alive, with a
 * random animation speed and one of two facings. Returns the vine or 0.
 */

typedef struct Moby Moby;
typedef struct MobyType MobyType;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[3];
} MATRIX3;

typedef struct {
    char pad_00[0x10];
    float speed;            /* 0x10 */
} ANIM_State;

typedef struct {
    Moby *target;           /* 0x00 */
    MATRIX3 rotation;       /* 0x04 */
} TangleVineState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;     /* 0x45 */
    char pad_46[2];
    ANIM_State *anim;       /* 0x48 */
    char pad_4C[0xC];
    TangleVineState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
};

extern MobyType *D_L01_0026CA84;

extern int rand(void);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const void *matrix, unsigned int flags, void *data);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void VEC_ConstructRotZMat3__FP7MATRIX3f(MATRIX3 *m, float angle);
extern void TangleVine_UpdateMatrix__FP4Moby(Moby *self);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + (float)rand() * (1.0f / 2147483648.0f) * range;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

Moby *TangleVine_Spawn__FP4MobyPC4VEC3T0(Moby *parent, const VEC3 *pos, Moby *target)
{
    Moby *vine;
    TangleVineState *state;
    float angle;

    if (target == 0 || (target->flags & 6)) {
        return 0;
    }
    vine = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L01_0026CA84, 0x36CFEEA3, parent, 0xFF, 0);
    if (vine == 0) {
        return 0;
    }
    state = vine->state;
    state->target = target;
    MOBY_SnapMobyAnim__FP4MobyUif(vine, 0, 0.0f);
    vine->anim->speed = RandomRange(0.8f, 1.2f);
    angle = 0.0f;
    if (rand() & 1) {
        angle = 3.14159274f;
    }
    VEC_ConstructRotZMat3__FP7MATRIX3f(&state->rotation, angle);
    CopyVec3(&vine->pos, pos);
    vine->pos.y += 0.1f;
    TangleVine_UpdateMatrix__FP4Moby(vine);
    vine->mode = 0;
    vine->flags |= 0x800000;
    return vine;
}

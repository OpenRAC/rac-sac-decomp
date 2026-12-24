/* ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b -- 976 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a medium amoeboid off its parent and knocks it back in a random direction,
 * moving the parent along by the same offset. Returns the new moby, or 0 when it
 * cannot be created. The random offset is cleared as a whole before two of its
 * components are written, as in the retail code.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 at;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct Moby;

typedef struct MobyType {
    char pad_00[0x14];
    int (*init)(struct Moby *moby); /* 0x14 */
} MobyType;

typedef struct Navigate {
    char pad_00[0x10];
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    char pad_1C[0x16];
    unsigned char unk_32;           /* 0x32 */
} Navigate;

typedef struct StateMachine {
    char pad_00[0x208];
} StateMachine;

typedef struct ArenaGetHit {
    int unk_00;
} ArenaGetHit;

typedef struct AmoeboidState {
    char pad_00[0x20];
    struct Moby *controller;        /* 0x20 */
    char pad_24[0x80];
    StateMachine machine;           /* 0xA4 */
    ArenaGetHit getHit;             /* 0x2AC */
} AmoeboidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    Navigate *navigate;             /* 0x54 */
    AmoeboidState *state;           /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

extern float D_L03_002D4258;
extern float D_L03_002D4538;

extern float sqrtf(float x);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
    ArenaGetHit *self, Navigate *navigate, float a2, float speed, float a4, const VEC4 *pos, const VEC4 *direction,
    int damageType, Moby *source, const void *anims);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);

#define AMOEBOID 0xE58DCD01
#define AMOEBOID_FORM_FROM_LARGE 0xDA8A5F6D
#define AMOEBOID_FORM_MEDIUM 0xAD8D6FFB

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    Scale(v, v, length / Length(v));
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float RandomRange(float min, float max)
{
    float span = max - min;

    return min + span * (rand() * (1.0f / 2147483648.0f));
}

/* A random offset on the ground plane. */
static __inline__ VEC4 RandomOffset(void)
{
    VEC4 offset = { 0.0f, 0.0f, 0.0f, 0.0f };
    float limit = D_L03_002D4258;

    offset.x = RandomRange(-limit, limit) * 2.0f;
    offset.z = RandomRange(-limit, limit) * 2.0f;
    return offset;
}

static __inline__ int Succeeded(int result)
{
    return result == 1;
}

Moby *ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b(Moby *self, Navigate *parentNavigate, Moby *controller, int fromLarge)
{
    Moby *moby;

    if (fromLarge) {
        moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(AMOEBOID, AMOEBOID_FORM_FROM_LARGE, &self->matrix, 0);
        SetLength(&moby->matrix.left, 1.0f);
        SetLength(&moby->matrix.up, 1.0f);
        SetLength(&moby->matrix.at, 1.0f);
    } else {
        moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(AMOEBOID, AMOEBOID_FORM_MEDIUM, &self->matrix, 0);
    }
    if (moby != 0) {
        AmoeboidState *state = moby->state;
        Navigate *navigate = moby->navigate;
        VEC4 push;

        state->controller = controller;
        navigate->unk_18 = parentNavigate->unk_18;
        navigate->unk_14 = parentNavigate->unk_14;
        navigate->unk_32 = parentNavigate->unk_32;
        navigate->unk_10 = parentNavigate->unk_10;
        if (!Succeeded(moby->type->init(moby))) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            return 0;
        }
        moby->flags &= ~0x20;
        moby->flags &= ~0x10;
        push = RandomOffset();
        SetActiveState__12StateMachineP5State(&state->machine, &state->getHit);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(
            &state->getHit, navigate, 0.0f, D_L03_002D4538, 0.1f, &self->matrix.pos, &push, 0, self, 0);
        Add(&self->matrix.pos, &self->matrix.pos, &push);
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, &moby->matrix.pos, 0, 4);
    }
    return moby;
}

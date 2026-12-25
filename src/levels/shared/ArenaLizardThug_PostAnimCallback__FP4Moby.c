/* ArenaLizardThug_PostAnimCallback__FP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the animation callback to the thug's state machine and to its effects, then
 * sets the three axes of a large thug back to their scale of 1.75.
 */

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

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct StateMachine {
    char pad_00[0x38C];
} StateMachine;

typedef struct EffectCallbackManager {
    void *first;                    /* 0x00 */
} EffectCallbackManager;

typedef struct LizardThugState {
    char pad_00[0xA8];
    StateMachine machine;           /* 0x0A8 */
    EffectCallbackManager effects;  /* 0x434 */
} LizardThugState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    LizardThugState *state;         /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

/* The large thug has a form of its own. */
static __inline__ int IsLargeThug(const Moby *moby)
{
    return moby->type->forms[moby->form].id == 0x0E49420F;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float scale;

    scale = length / Length(v);
    Scale(v, scale);
}

void ArenaLizardThug_PostAnimCallback__FP4Moby(Moby *self)
{
    LizardThugState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    if (IsLargeThug(self)) {
        SetLength(&self->matrix.right, 1.75f);
        SetLength(&self->matrix.up, 1.75f);
        SetLength(&self->matrix.forward, 1.75f);
    }
}

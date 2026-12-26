/* ChangeSubstate__18JackState_WalkPathUi -- 968 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters a part of the walk along the path: standing, walking (placed at the
 * start of the path when it has just begun) or the end pose.
 * The w of the right and up rows is cleared twice, and the last position is set from the
 * path and then again from the object: the retail code itself does all these stores.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    struct JackParams *params;              /* 0x54 */
    struct JackVars *state;                 /* 0x58 */
} Moby;

typedef struct {
    int unk_00;
    VEC4 *points;                           /* 0x04 */
} Path;

typedef struct JackParams {
    Path *path;                             /* 0x00 */
    int unk_04;
    Moby *kingpin;                          /* 0x08 */
} JackParams;

typedef struct JackVars {
    char pad_00[0x20];
    int anim;                               /* 0x20 */
    char pad_24[0x14];
    VEC3 lastPos;                           /* 0x38 */
} JackVars;

typedef struct JackWalkPathMachine {
    char pad_00[0xC];
    unsigned int *substate;                 /* 0x0C */
    Moby *moby;                             /* 0x10 */
} JackWalkPathMachine;

typedef struct {
    int unk_00;
    JackWalkPathMachine *machine;           /* 0x04 */
} JackState_WalkPath;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
                                               float start);
extern void Kingpin_FollowJack__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(lengthSq < 9.53674316e-07f)) {
        float inv = 1.0f / sqrtf(lengthSq);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void ChangeSubstate__18JackState_WalkPathUi(JackState_WalkPath *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    JackParams *params = moby->params;
    JackVars *state = moby->state;
    unsigned int previous = *self->machine->substate;

    *self->machine->substate = substate;
    switch (substate) {
    case 0:
        state->anim = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.1f, 0, 1, 0.0f);
        break;
    case 1:
        moby->mode = 1;
        if (previous == 4 || previous == 0) {
            Sub((VEC3 *)&moby->forward, (const VEC3 *)&params->path->points[1],
                (const VEC3 *)&params->path->points[0]);
            Normalize((VEC3 *)&moby->forward);
            Cross((VEC3 *)&moby->right, &G_UpVector, (const VEC3 *)&moby->forward);
            moby->right.w = 0.0f;
            Normalize((VEC3 *)&moby->right);
            Cross((VEC3 *)&moby->up, (const VEC3 *)&moby->forward, (const VEC3 *)&moby->right);
            moby->up.w = 0.0f;
            Copy((VEC3 *)&moby->pos, (const VEC3 *)&params->path->points[0]);
            Copy(&state->lastPos, (const VEC3 *)&params->path->points[0]);
            moby->right.w = 0.0f;
            moby->up.w = 0.0f;
            moby->forward.w = 0.0f;
            moby->pos.w = 1.0f;
            Kingpin_FollowJack__FP4Moby(params->kingpin);
        }
        Copy(&state->lastPos, (const VEC3 *)&moby->pos);
        state->anim = 20;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 20, 0.1f, 0, 1, 0.0f);
        break;
    case 2:
        state->anim = 21;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 21, 0.1f, 0, 1, 0.0f);
        break;
    }
}

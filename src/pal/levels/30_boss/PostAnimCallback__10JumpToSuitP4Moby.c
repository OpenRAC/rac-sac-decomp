/* PostAnimCallback__10JumpToSuitP4Moby -- 672 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves Klunk along an arc into the suit and turns him to its direction once
 * the suit has left its chamber.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct {
    char pad_00[0x7C];
    int anim;                               /* 0x7C */
} KlunkVars;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    struct KlunkParams *params;             /* 0x54 */
    KlunkVars *state;                       /* 0x58 */
} Moby;

typedef struct KlunkParams {
    char pad_00[0x38];
    Moby *controller;                       /* 0x38 */
} KlunkParams;

typedef struct {
    int unk_00;
    VEC3 startPos;                          /* 0x04 */
    VEC3 startForward;                      /* 0x10 */
    float progress;                         /* 0x1C */
} JumpVars;

typedef struct {
    char pad_00[0xC];
    JumpVars *vars;                         /* 0x0C */
} KlunkMachine;

typedef struct {
    int unk_00;
    KlunkMachine *machine;                  /* 0x04 */
} JumpToSuit;

extern float sqrtf(float x);
extern int FinalBossFightController_IsSuitOutOfChamber__FP4Moby(Moby *controller);
extern MATRIX4 *FinalBossFightController_GetKlunkDesiredMatrix__FP4Moby(Moby *controller);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
                                               float start);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void Klunk_Moved__FP4Moby(Moby *moby);
extern void Klunk_UpdateCamera__FP4Moby(Moby *moby);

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

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *v)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ unsigned char Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    inv = 1.0f / sqrtf(lengthSq);
    Scale(v, inv, v);
    return 1;
}

static __inline__ float Arc(float t)
{
    float x = t + t - 1.0f;
    return -(x * x) + 1.0f;
}

void PostAnimCallback__10JumpToSuitP4Moby(JumpToSuit *self, Moby *moby)
{
    KlunkParams *params = moby->params;
    JumpVars *vars = self->machine->vars;

    if (FinalBossFightController_IsSuitOutOfChamber__FP4Moby(params->controller)) {
        MATRIX4 *target;
        VEC3 delta;
        VEC3 step;
        VEC3 pos;
        VEC3 forward;
        float t;

        if (vars->progress == 0.0f) {
            moby->state->anim = 3;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, 0.0f);
        }
        vars->progress += (1.0f / 25.0f) / 1.5f;
        if (vars->progress > 1.0f)
            vars->progress = 1.0f;

        target = FinalBossFightController_GetKlunkDesiredMatrix__FP4Moby(params->controller);
        Sub(&delta, (const VEC3 *)&target->row[3], &vars->startPos);
        Scale(&step, vars->progress, &delta);
        Add(&pos, &vars->startPos, &step);
        Copy((VEC3 *)&moby->matrix.row[3], &pos);
        moby->matrix.row[3].y += Arc(vars->progress) * 2.5f;

        t = vars->progress;
        forward.x = Lerp(vars->startForward.x, target->row[2].x, t);
        forward.y = Lerp(vars->startForward.y, target->row[2].y, t);
        forward.z = Lerp(vars->startForward.z, target->row[2].z, t);
        if (Normalize(&forward)) {
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&moby->matrix.row[0], (VEC3 *)&moby->matrix.row[1], &forward);
            Copy((VEC3 *)&moby->matrix.row[2], &forward);
        }
        Klunk_Moved__FP4Moby(moby);
        Klunk_UpdateCamera__FP4Moby(moby);
    }
}

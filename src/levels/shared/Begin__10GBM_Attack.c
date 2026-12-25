/* Begin__10GBM_Attack -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack on an electrode: creates the particle group, copies the
 * matrix of the gadgetbot and clears the electricity slots. When the bot faces
 * its target it begins the attack animation, otherwise it first turns;
 * for that animation the gadgetbot is read from the state machine a second time.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Matrix {
    VEC4 row[4];
} Matrix;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    Matrix matrix;              /* 0x00 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    struct GadgetBotState *state;   /* 0x58 */
} Moby;

typedef struct GadgetBotState {
    char pad_00[0x88];
    Moby *target;               /* 0x88 */
} GadgetBotState;

typedef struct AttackData {
    int phase;                  /* 0x00 */
    char pad_04[4];
    char group[0x14];           /* 0x08: particle group */
    Matrix matrix;              /* 0x1C */
    void *electricity[6];       /* 0x5C */
    char pad_74[0x48];
    VEC4 end;                   /* 0xBC */
} AttackData;

typedef struct StateMachine {
    char pad_00[0x0C];
    AttackData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_Attack {
    void *unk_00;
    StateMachine *machine;      /* 0x04 */
} GBM_Attack;

extern int D_L20_00206AF4;
extern float sqrtf(float x);
extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int count, int mode);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float Dot(const VEC3 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void Begin__10GBM_Attack(GBM_Attack *self)
{
    AttackData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    GadgetBotState *state = moby->state;

    if (state->target != 0 && state->target->type->id == 0xA75103E8) {
        VEC3 direction;
        unsigned int i;

        PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(data->group, D_L20_00206AF4, 0);
        CopyMatrix(&data->matrix, &moby->matrix);
        for (i = 0; i < 6; i++) {
            data->electricity[i] = 0;
        }
        Subtract(&direction, &state->target->matrix.row[3], &moby->matrix.row[3]);
        Normalize(&direction);
        if (Dot(&direction, &moby->matrix.row[2]) >= 0.95f) {
            data->phase = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, 0.0f);
        } else {
            if (MOBY_GetMobyAnim__FPC4Moby(moby) != 6) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 6, 0.125f, 0, 1, 0.0f);
            }
            data->phase = 0;
        }
    }
}

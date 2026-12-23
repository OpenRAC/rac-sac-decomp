/* Update__16GadgetBotGetHelmf -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the bot towards the helmet and, once the animation is far enough,
 * sends the helmet to a point just above the bot.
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
    VEC4 row[4];
} MATRIX4;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
} SpringParams;

typedef struct HelmState {
    char pad_000[0x220];
    struct Moby *helm; /* 0x220 */
} HelmState;

typedef struct Moby {
    VEC4 right;       /* 0x00 */
    VEC4 up;          /* 0x10 */
    VEC4 forward;     /* 0x20 */
    VEC3 pos;         /* 0x30 */
    float unk_3C;
    char pad_40[0x18];
    HelmState *state; /* 0x58 */
} Moby;

typedef struct TurnData {
    float speed; /* 0x00 */
    float angle; /* 0x04 */
} TurnData;

typedef struct StateMachine {
    char pad_00[0xC];
    TurnData *data; /* 0x0C */
    Moby *moby;     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern SpringParams D_L04_002CCCF4;

extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *dir, const SpringParams *spring);
extern int GadgetBotHelm_IsInOnGround__FP4Moby(Moby *helm);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void GadgetBotHelm_GoToHead__FP4MobyT0PC7MATRIX4(Moby *helm, Moby *bot, const MATRIX4 *matrix);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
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

void Update__16GadgetBotGetHelmf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    TurnData *data = self->machine->data;
    HelmState *state = moby->state;
    VEC3 dir;

    Subtract(&dir, &state->helm->pos, &moby->pos);
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams((MATRIX4 *)moby, &data->speed, &data->angle, &dir, &D_L04_002CCCF4);
    if (GadgetBotHelm_IsInOnGround__FP4Moby(state->helm) && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.6f) {
        MATRIX4 head;

        CopyMatrix(&head, (const MATRIX4 *)moby);
        head.row[3].y += 0.375f;
        GadgetBotHelm_GoToHead__FP4MobyT0PC7MATRIX4(state->helm, moby, &head);
    }
}

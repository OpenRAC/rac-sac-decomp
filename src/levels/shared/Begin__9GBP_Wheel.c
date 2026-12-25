/* Begin__9GBP_Wheel -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers where the bot stands and faces, clears the progress of the state
 * and starts the walk animation. The start time of the animation is read back
 * from a field that was just set to zero.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    float pad_2C;
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct WheelData {
    VEC3 startPos;              /* 0x00 */
    VEC3 startDir;              /* 0x0C */
    VEC3 offset;                /* 0x18 */
    Moby *wheel;                /* 0x24 */
    float time;                 /* 0x28 */
    int phase;                  /* 0x2C */
    float field_30;
    float field_34;
    float field_38;
} WheelData;

typedef struct StateMachine {
    char pad_00[0xC];
    WheelData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__9GBP_Wheel(State *self)
{
    WheelData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->time = 0.0f;
    data->phase = 0;
    CopyVec3(&data->startPos, &moby->pos);
    CopyVec3(&data->startDir, &moby->forward);
    data->field_30 = 0.0f;
    data->field_34 = 0.0f;
    data->field_38 = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.125f, 0, 1, data->field_30);
}

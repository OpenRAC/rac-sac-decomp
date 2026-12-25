/* Begin__12ChuuninEnter -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the entry animation, moves the enemy two units back and keeps both
 * ends of the way on the ground plane. Both the start and the end are stored
 * twice with the same values.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct State {
    int unk_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const void *vtbl; /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x4];
    State *current; /* 0x04 */
    char pad_08[0x4];
    void *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

/* Start and end of the entry on the ground plane. */
typedef struct ChuuninEnterData {
    VEC2 start; /* 0x00 */
    VEC2 end; /* 0x08 */
} ChuuninEnterData;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void CopyXZ(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void AddScaledXZ(VEC4 *out, const VEC4 *direction, float scale)
{
    float x = direction->x * scale;
    float z = direction->z * scale;

    out->x += x;
    out->z += z;
}

void Begin__12ChuuninEnter(State *self)
{
    Moby *moby = self->machine->moby;
    ChuuninEnterData *data = self->machine->data;

    CopyXZ(&data->end, &moby->matrix.pos);
    CopyXZ(&data->end, &moby->matrix.pos);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.125f, 0, 1, 0.0f);
    AddScaledXZ(&moby->matrix.pos, &moby->matrix.forward, -2.0f);
    CopyXZ(&data->start, &moby->matrix.pos);
    CopyXZ(&data->start, &moby->matrix.pos);
}

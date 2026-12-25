/* Begin__17ChuuninFireBreath -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the data of the fire breath, starts its first animation and sets
 * a flag of the enemy that the end of the state clears.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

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

typedef struct ChuuninFireBreathData {
    float length; /* 0x00 */
    float timer; /* 0x04 */
    VEC2 turn; /* 0x08, angle and speed */
    unsigned char waiting; /* 0x10 */
} ChuuninFireBreathData;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
} Moby;

extern const VEC3 g_zeroVec3;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void CopyXZ(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

void Begin__17ChuuninFireBreath(State *self)
{
    ChuuninFireBreathData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->length = 0.0f;
    data->timer = 0.0f;
    CopyXZ(&data->turn, &g_zeroVec3);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
    moby->flags |= 0x40000;
}

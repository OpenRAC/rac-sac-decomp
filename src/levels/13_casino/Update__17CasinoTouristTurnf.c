/* Update__17CasinoTouristTurnf -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the tourist from its starting direction to a stored target direction
 * while the timer runs out, then settles on the latter.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct TouristContent {
    char pad_00[0x188];
    VEC4 targetForward; /* 0x188 */
} TouristContent;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    TouristContent *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

typedef struct TouristMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} TouristMachine;

typedef struct CasinoTouristTurn {
    char pad_00[0x4];
    TouristMachine *machine; /* 0x04 */
    char pad_08[0x10];
    VEC4 startForward; /* 0x18 */
} CasinoTouristTurn;

extern const VEC3 G_UpVector;

extern void VEC_Slerp__FP4VEC4N20fb(VEC4 *out, VEC4 *from, VEC4 *to, float t, int normalize);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void Update__17CasinoTouristTurnf(CasinoTouristTurn *self, float deltaTime)
{
    Moby *moby = self->machine->moby;
    TouristContent *state = moby->state;

    if (moby->timer > 0.01f) {
        VEC_Slerp__FP4VEC4N20fb(&moby->matrix.forward, &self->startForward, &state->targetForward, 1.0f - moby->timer, 1);
        Cross(&moby->matrix.right, &G_UpVector, &moby->matrix.forward);
    } else {
        Copy(&moby->matrix.forward, &state->targetForward);
    }
}

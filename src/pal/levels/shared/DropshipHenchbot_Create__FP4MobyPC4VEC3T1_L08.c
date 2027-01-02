/* DropshipHenchbot_Create__FP4MobyPC4VEC3T1 -- 528 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a henchbot thrown out of a dropship: gives it the velocity that carries it
 * from the start to the target in twelve frames, faces it that way and plays the
 * drop sound.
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

typedef struct HenchbotState {
    struct Moby *dropship; /* 0x00 */
    VEC3 velocity; /* 0x04 */
} HenchbotState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    HenchbotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct SoundHandle {
    int bank;
    int id;
} SoundHandle;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern SoundHandle *EnemyDropship_GetSound__F18EnemyDropshipSound(int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void ScaleXZ(VEC3 *out, const VEC3 *in, float s)
{
    out->x = in->x * s;
    out->z = in->z * s;
}

static __inline__ void NormalizeTo(VEC4 *out, const VEC3 *in)
{
    float inv;

    inv = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

void DropshipHenchbot_Create__FP4MobyPC4VEC3T1(Moby *dropship, const VEC3 *start, const VEC3 *target)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xE9CCE8EF, 0xE9CCE8EF, 0, 0);

    if (moby != 0) {
        HenchbotState *state = moby->state;
        VEC3 delta;

        moby->flags |= 0x800;
        Subtract(&delta, target, start);
        ScaleXZ(&state->velocity, &delta, 1.0f / 12.0f);
        state->velocity.y = delta.y * (1.0f / 12.0f) + 8.0f * (1.0f / 25.0f) * (1.0f / 25.0f) * 12.0f * 0.5f;
        Copy3(&moby->matrix.pos, start);
        NormalizeTo(&moby->matrix.forward, &state->velocity);
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&moby->matrix.right, (VEC3 *)&moby->matrix.up, (const VEC3 *)&moby->matrix.forward);
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, 0.5f, 0.5f, 0.5f);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, EnemyDropship_GetSound__F18EnemyDropshipSound(1), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        VehicleSection_RegisterDynamicMoby__FP4Moby(moby);
        moby->timer = 250.0f;
        state->dropship = dropship;
    }
}

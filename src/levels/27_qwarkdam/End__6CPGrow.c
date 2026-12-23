/* End__6CPGrow -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the growth scale back out of the enemy's matrix when the state ends,
 * unless the enemy is in mode 3.
 */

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

typedef struct EnemyState {
    char pad_00[0x114];
    float scale; /* 0x114 */
} EnemyState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    EnemyState *state; /* 0x58 */
} Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateOwner;

typedef struct CPGrow {
    char pad_00[0x4];
    StateOwner *owner; /* 0x04 */
    char pad_08[0x8];
    int finished; /* 0x10 */
} CPGrow;

static __inline__ void Scale(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

void End__6CPGrow(CPGrow *self)
{
    Moby *moby = self->owner->moby;
    EnemyState *state = moby->state;
    float scale;

    if (moby->mode != 3) {
        scale = 1.0f / state->scale;
        Scale(&moby->matrix.right, &moby->matrix.right, scale);
        Scale(&moby->matrix.up, &moby->matrix.up, scale);
        Scale(&moby->matrix.forward, &moby->matrix.forward, scale);
        state->scale = 1.0f;
        self->finished = 1;
    }
}

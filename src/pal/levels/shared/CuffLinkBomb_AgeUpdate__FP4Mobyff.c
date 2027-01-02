/* CuffLinkBomb_AgeUpdate__FP4Mobyff -- 232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ages the bomb over three seconds while its direction keeps turning; once it is full
 * grown the turn stops at the upright position. The size follows the age between
 * the two given limits.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct State {
    char pad_00[0x38];
    float size;                 /* 0x38 */
    char pad_3C[0x54];
    float age;                  /* 0x90 */
    VEC2 spin;                  /* 0x94 */
} State;

typedef struct Moby {
    char pad_00[0x58];
    State *state;               /* 0x58 */
} Moby;

extern VEC2 D_L01_003B1D40;

static __inline__ void Rotate(VEC2 *v, const VEC2 *step)
{
    float x = step->x * v->x - step->y * v->y;
    float y = step->x * v->y + step->y * v->x;
    v->x = x;
    v->y = y;
}

void CuffLinkBomb_AgeUpdate__FP4Mobyff(Moby *self, float minSize, float maxSize)
{
    State *state = self->state;

    state->age += 1.0f / (3.0f * 50.0f);
    if (state->age > 1.0f) {
        state->age = 1.0f;
        if (state->spin.x >= 0.95f)
            state->spin.x = 1.0f;
        else
            Rotate(&state->spin, &D_L01_003B1D40);
    } else {
        Rotate(&state->spin, &D_L01_003B1D40);
    }
    state->size = (maxSize - minSize) * state->age + minSize;
}

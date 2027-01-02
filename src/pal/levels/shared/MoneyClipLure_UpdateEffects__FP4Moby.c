/* MoneyClipLure_UpdateEffects__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the lure's glow cycle and lights its surroundings. The raised light
 * position is computed but never read, as in the retail code: the light is placed
 * at the lure's own position.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MoneyClipLure_State {
    char pad_00[0x5C];
    float glow;                             /* 0x5C */
} MoneyClipLure_State;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    float unk_2C;                           /* 0x2C */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    MoneyClipLure_State *state;             /* 0x58 */
} Moby;

extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(const VEC3 *pos, unsigned int color, float radius);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void MoneyClipLure_UpdateEffects__FP4Moby(Moby *moby)
{
    MoneyClipLure_State *state = moby->state;
    VEC3 lightPos;

    state->glow += 1.0f / 50.0f;
    if (state->glow > 1.0f)
        state->glow -= 1.0f;

    AddScaled(&lightPos, &moby->pos, &moby->up, 0.3f);
    LIGHT_DynamicPointLight__FPC4VEC3Uif(&moby->pos, 0x6633DE11, 3.0f);
}

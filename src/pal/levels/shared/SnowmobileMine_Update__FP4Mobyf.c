/* SnowmobileMine_Update__FP4Mobyf -- 324 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Hurts what comes near the mine and blows it up when it hits something or its
 * life runs out. It blinks between two colours. The mine ignores its maker while
 * it does the damage, as long as that moby is alive.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SnowmobileMineState {
    struct Moby *owner;             /* 0x00 */
} SnowmobileMineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    SnowmobileMineState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x4];
    unsigned int color;             /* 0x6C */
    float life;                     /* 0x70 */
} Moby;

extern void SnowmobileMine_Ignore__FP4Mobyb(Moby *moby, int ignore);
extern void SnowmobileMine_Explode__FP4Moby(Moby *self);
extern float VehicleEnemy_GetDamageModifier__Fv(void);
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos,
    float radius, float damage, Moby *source, unsigned int formFlags, unsigned int typeFlags,
    unsigned int ignoreFlags, int type, int strength, unsigned int extra);

#define COLOR_YELLOW 0xFF00FFFF
#define COLOR_RED 0xFF0000FF

void SnowmobileMine_Update__FP4Mobyf(Moby *self, float dt)
{
    SnowmobileMineState *state = self->state;
    int hit;

    if (state->owner != 0 && (state->owner->flags & 6) != 0) {
        state->owner = 0;
    }
    if (state->owner != 0) {
        SnowmobileMine_Ignore__FP4Mobyb(state->owner, 1);
    }
    hit = GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
        &self->pos, 0.1f, VehicleEnemy_GetDamageModifier__Fv() * 10.0f, self, 0x29, 1, 0x8002, 0, 2, 0);
    if (state->owner != 0) {
        SnowmobileMine_Ignore__FP4Mobyb(state->owner, 0);
    }
    if (hit) {
        SnowmobileMine_Explode__FP4Moby(self);
    } else {
        self->life -= 1.0f;
        if (self->life <= 0.0f) {
            SnowmobileMine_Explode__FP4Moby(self);
        }
    }
    if ((int)self->life % 7 == 0) {
        if (self->color == COLOR_YELLOW) {
            self->color = COLOR_RED;
        } else {
            self->color = COLOR_YELLOW;
        }
    }
}

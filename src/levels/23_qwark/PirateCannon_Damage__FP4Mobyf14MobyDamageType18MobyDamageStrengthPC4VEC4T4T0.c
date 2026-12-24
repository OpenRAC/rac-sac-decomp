/* PirateCannon_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage from the cannon's health. When none is left, the gunner of the cannon is hit too.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef int (*DamageFn)(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFn damage;                /* 0x20 */
} MobyType;

typedef struct PirateCannonParams {
    char pad_00[4];
    Moby *gunner;                   /* 0x04 */
} PirateCannonParams;

typedef struct PirateCannonState {
    char pad_00[0x98];
    float health;                   /* 0x98 */
} PirateCannonState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    PirateCannonParams *params;     /* 0x54 */
    PirateCannonState *state;       /* 0x58 */
};

int PirateCannon_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    PirateCannonState *state = moby->state;
    PirateCannonParams *params = moby->params;

    if (state->health <= 0.0f) {
        return 0;
    }
    state->health -= damage;
    if (state->health <= 0.0f) {
        Moby *gunner = params->gunner;

        if (gunner != 0 && gunner->type->damage != 0) {
            gunner->type->damage(gunner, 0.0f, type, strength, pos, dir, source);
        }
    }
    return 2;
}

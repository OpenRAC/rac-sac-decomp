/* Lvl07Camera_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages a security camera: raises the alarm and takes the health away. A camera
 * without health blows up unless its parameters forbid it.
 */

typedef struct Moby {
    char pad_00[0x30];
    float pos[4];                           /* 0x30 */
    char pad_40[0x14];
    struct Params *params;                  /* 0x54 */
    struct State *state;                    /* 0x58 */
} Moby;

typedef struct Params {
    char pad_00[0x38];
    Moby *bottom;                           /* 0x38 */
    char pad_3C[6];
    unsigned char indestructible;           /* 0x42 */
} Params;

typedef struct State {
    float health;                           /* 0x00 */
} State;

extern void Lvl07CameraBottom_DamageAlertChange__FP4MobyPC4VEC3(Moby *self, const void *point);
extern void Lvl07Camera_Asplode__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const void *pos);

/* Takes health away and tells whether none is left. */
static __inline__ int LoseHealth(float *health, float damage)
{
    *health -= damage;
    return *health <= 0.0f;
}

int Lvl07Camera_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const void *point, const void *direction,
    const void *normal, Moby *source)
{
    Params *params = self->params;
    State *state = self->state;

    Lvl07CameraBottom_DamageAlertChange__FP4MobyPC4VEC3(params->bottom, point);
    if (LoseHealth(&state->health, damage)) {
        if (params->indestructible) {
            return 0;
        }
        Lvl07Camera_Asplode__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 3;
    }
    if (type != 0) {
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0xE, self->pos);
        return 2;
    }
    return -1;
}

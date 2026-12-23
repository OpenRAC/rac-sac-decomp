/* FireProjectile__12ChuuninShoot -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches a fireball from a fixed point in the space of the moby; a clone fires
 * nothing.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;                     /* 0x45 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} State;

/* The muzzle, relative to the moby. */
extern const VEC3 D_L04_002CB598;
extern void ChuuninFireball_Launch__FPC4VEC4PC4VEC3P4Moby(const VEC4 *direction, const VEC3 *pos, Moby *owner);

/* out = base + axis * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

void FireProjectile__12ChuuninShoot(State *self)
{
    Moby *moby = self->machine->moby;

    if (moby->mode != 4) {
        VEC3 pos;

        AddScaled(&pos, (const VEC3 *)&moby->pos, &moby->right, D_L04_002CB598.x);
        AddScaled(&pos, &pos, &moby->forward, D_L04_002CB598.y);
        AddScaled(&pos, &pos, &moby->up, D_L04_002CB598.z);
        ChuuninFireball_Launch__FPC4VEC4PC4VEC3P4Moby(&moby->up, &pos, moby);
    }
}

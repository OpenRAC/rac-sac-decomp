/* MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the general magnaboots movement and then adds the jump velocity to
 * the position.
 */

struct PLAYER;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC4 pos;                   /* 0x030 */
    char pad_040[0xC90];
    VEC4 jumpVelocity;          /* 0xCD0 */
} RATCHET;

extern void MAGNABOOTS_UpdateMovementGeneral__FP6PLAYERP4VEC4f(struct PLAYER *player, VEC4 *direction, float speed);

static __inline__ void Add(VEC4 *out, const VEC4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

void MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(RATCHET *self, VEC4 *direction, float speed)
{
    MAGNABOOTS_UpdateMovementGeneral__FP6PLAYERP4VEC4f((struct PLAYER *)self, direction, speed);
    Add(&self->pos, &self->jumpVelocity);
}

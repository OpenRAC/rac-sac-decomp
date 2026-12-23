/* PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales two components of a velocity vector by the given factor, stores
 * them in the player record, folds them into the position, clears a word
 * and sets the scale field to 1.0.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_048EE8.c.
 */

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x6C];
    VEC4 velocity;              /* 0xAC */
} PLAYER;

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(PLAYER *self, VEC4 *move, float scale)
{
    self->velocity.x = move->x * scale;
    self->velocity.z = move->z * scale;
    self->velocity.w = 0.0f;
    Add(&self->pos, &self->pos, &self->velocity);
    self->pos.w = 1.0f;
}

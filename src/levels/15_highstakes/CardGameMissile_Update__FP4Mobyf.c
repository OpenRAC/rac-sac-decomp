/* CardGameMissile_Update__FP4Mobyf -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Accelerates the missile and moves it along its forward direction.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CardGameMissile {
    float speed;               /* 0x00 */
    unsigned int sound;        /* 0x04 */
} CardGameMissile;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;              /* 0x20 */
    char pad_2C[0x04];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x1C];
    CardGameMissile *state;  /* 0x58 */
} Moby;

static __inline__ void AddScaled(VEC3 *out, const VEC3 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

void CardGameMissile_Update__FP4Mobyf(Moby *self, float dt)
{
    CardGameMissile *missile = self->state;

    missile->speed += 0.2f;
    AddScaled(&self->pos, &self->forward, missile->speed * dt);
}

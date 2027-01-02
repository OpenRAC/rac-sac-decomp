/* CardGameWeight_Update__FP4Mobyf -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the weight fall until it rests on the floor. The value returned by the
 * fall routine is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CardGameWeight {
    VEC3 velocity;             /* 0x00 */
    unsigned char falling;     /* 0x0C */
} CardGameWeight;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x1C];
    CardGameWeight *state;     /* 0x58 */
} Moby;

extern int GU_IsOnFloor__FPC4VEC3fPfbii(const VEC3 *pos, float height, float *floorY, int flag, int mask, int unk);
extern int GU_Fall__FP4VEC3fT0fii(VEC3 *pos, float radius, VEC3 *velocity, float gravity, int mask, int unk);

void CardGameWeight_Update__FP4Mobyf(Moby *self, float dt)
{
    CardGameWeight *weight = self->state;
    float floorY;

    if (weight->falling) {
        if ((unsigned char)GU_IsOnFloor__FPC4VEC3fPfbii(&self->pos, 0.01f, &floorY, 1, 0x38, 0)) {
            self->pos.y = floorY;
            weight->velocity.x = 0.0f;
            weight->velocity.y = 0.0f;
            weight->velocity.z = 0.0f;
            weight->falling = 0;
        } else {
            GU_Fall__FP4VEC3fT0fii(&self->pos, 0.5f, &weight->velocity, 39.2f * (1.0f / 50.0f) * (1.0f / 50.0f), 0x28, 0);
        }
    }
}

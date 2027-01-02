/* CardGameBomb_Update__FP4Mobyf -- 220 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the bomb flashing and lets it fall until it rests on the floor.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CardGameBomb {
    VEC3 velocity;             /* 0x00 */
    unsigned char falling;     /* 0x0C */
} CardGameBomb;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x1C];
    CardGameBomb *state;     /* 0x58 */
} Moby;

extern int GU_IsOnFloor__FPC4VEC3fPfbii(const VEC3 *pos, float height, float *floorY, int flag, int mask, int unk);
extern void GU_Fall__FP4VEC3fT0fii(VEC3 *pos, float radius, VEC3 *velocity, float gravity, int mask, int unk);
extern int MobyColor_IsFlashing__FP4Moby(Moby *moby);
extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color, const void *params, int flag);
extern const char D_L15_00296EB8[];

void CardGameBomb_Update__FP4Mobyf(Moby *self, float dt)
{
    CardGameBomb *bomb = self->state;
    float floorY;

    if (!MobyColor_IsFlashing__FP4Moby(self)) {
        MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, D_L15_00296EB8, 0);
    }
    if (bomb->falling) {
        if ((unsigned char)GU_IsOnFloor__FPC4VEC3fPfbii(&self->pos, 0.02f, &floorY, 1, 0x38, 0)) {
            self->pos.y = floorY;
            bomb->velocity.x = 0.0f;
            bomb->velocity.y = 0.0f;
            bomb->velocity.z = 0.0f;
            bomb->falling = 0;
        } else {
            GU_Fall__FP4VEC3fT0fii(&self->pos, 0.3f, &bomb->velocity, 28.0f * (1.0f / 50.0f) * (1.0f / 50.0f), 0x28, 0);
        }
    }
}

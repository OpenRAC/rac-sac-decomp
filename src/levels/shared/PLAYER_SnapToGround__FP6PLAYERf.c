/* PLAYER_SnapToGround__FP6PLAYERf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clamps the moby of the player to the floor, sets its height from the floor value when
 * the clamp reports nothing, and moves the player to the position of the moby.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);

void PLAYER_SnapToGround__FP6PLAYERf(PLAYER *self, float height)
{
    float floor = 0.0f;
    unsigned char clamped = GU_ClampToFloor__FP4VEC3fPfb(&self->moby->pos, height, &floor, 1);

    if (!clamped) {
        self->moby->pos.y = floor;
    }
    PLAYER_SetPosition__FPC4VEC3(&self->moby->pos);
}

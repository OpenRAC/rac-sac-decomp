/* Lvl01Timing06_IntroWalkClank__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the player forward by one step of the distance left to walk and tells
 * whether the walk is over.
 * The w component of a local vector is stored and not read, as in the retail code.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x30];
    float walkDistance; /* 0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);

int Lvl01Timing06_IntroWalkClank__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    float step = self->walkDistance > 5.0f * (1.0f / 25.0f) ? 5.0f * (1.0f / 25.0f) : self->walkDistance;
    VEC4 position;
    Moby *moby;

    self->walkDistance -= step;
    position.y = player->matrix.pos.y;
    position.w = 1.0f;
    moby = player->moby;
    position.x = player->matrix.pos.x + moby->matrix.forward.x * step;
    position.z = player->matrix.pos.z + moby->matrix.forward.z * step;
    PLAYER_SetPosition__FPC4VEC3(&position);
    return self->walkDistance <= 0.0f;
}

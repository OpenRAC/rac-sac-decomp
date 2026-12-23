/* Lvl01TimingController_WalkPlayerForward__FffPf -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the player forward by one step, at most the distance that is left, and tells
 * whether the whole distance has been walked.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x220];
    MATRIX4 *facing;                /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);

int Lvl01TimingController_WalkPlayerForward__FffPf(float step, float dt, float *distanceLeft)
{
    PLAYER *player = g_pActivePlayer;
    const MATRIX4 *facing;
    float distance = step < *distanceLeft ? step : *distanceLeft;
    VEC4 pos;

    *distanceLeft -= distance;
    pos.y = player->matrix.pos.y;
    pos.w = 1.0f;
    facing = player->facing;
    pos.x = player->matrix.pos.x + facing->forward.x * distance;
    pos.z = player->matrix.pos.z + facing->forward.z * distance;
    PLAYER_SetPosition__FPC4VEC3((VEC3 *)&pos);
    return *distanceLeft <= 0.0f;
}

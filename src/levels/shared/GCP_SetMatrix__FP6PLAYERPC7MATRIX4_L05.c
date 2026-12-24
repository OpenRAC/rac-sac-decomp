/* GCP_SetMatrix__FP6PLAYERPC7MATRIX4 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the player with a matrix, applies the giant Clank scale to the moby
 * and restarts the turning motion at the yaw of the matrix.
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
    VEC4 row[4];
} MATRIX4;

typedef struct YawMotion {
    float current;      /* 0x00 */
    float speed;        /* 0x04 */
    float goal;         /* 0x08 */
} YawMotion;

typedef struct PLAYER {
    char pad_000[0x260];
    MATRIX4 *moby;          /* 0x260: starts with its matrix */
    char pad_264[0x884];
    float scale;            /* 0xAE8 */
    char pad_AEC[0x78];
    YawMotion yaw;          /* 0xB64 */
} PLAYER;

extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(const PLAYER *player, const VEC3 *direction);

void GCP_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *self, const MATRIX4 *matrix)
{
    float yaw;

    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(self, matrix);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, self->moby, self->scale, self->scale, self->scale);
    yaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(self, (const VEC3 *)&matrix->row[2]);
    self->yaw.goal = yaw;
    self->yaw.current = yaw;
    self->yaw.speed = 0.0f;
}

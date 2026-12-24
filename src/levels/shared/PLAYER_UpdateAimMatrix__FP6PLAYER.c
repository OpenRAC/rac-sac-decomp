/* PLAYER_UpdateAimMatrix__FP6PLAYER -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the aim matrix of the player: the first person matrix when that view
 * is active, a basis around the ground normal while flag 20 is set and the normal is
 * not close to vertical (else the matrix of the moby), or the player's own matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04D398.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 right;     /* 0x00 */
    VEC4 up;        /* 0x10 */
    VEC4 forward;   /* 0x20 */
    VEC4 position;  /* 0x30 */
} MATRIX4;

typedef struct {
    MATRIX4 matrix;             /* 0x000 */
    MATRIX4 aimMatrix;          /* 0x040 */
    char pad_80[0x120];
    VEC3 normal;                /* 0x1A0 */
    char pad_1AC[0xB4];
    MATRIX4 *moby;              /* 0x260, its matrix comes first */
    unsigned int abilities;     /* 0x264 */
} PLAYER;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern MATRIX4 *FIRSTPERSON_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC4 *left, VEC4 *up, const VEC3 *forward, const VEC4 *worldUp, const VEC4 *alternate);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void CopyVector(VEC4 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void SetPoint(VEC4 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 1.0f;
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->forward.x = src->forward.x;
    dst->forward.y = src->forward.y;
    dst->forward.z = src->forward.z;
    dst->forward.w = src->forward.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->position.x = src->position.x;
    dst->position.y = src->position.y;
    dst->position.z = src->position.z;
    dst->position.w = src->position.w;
}

void PLAYER_UpdateAimMatrix__FP6PLAYER(PLAYER *player)
{
    VEC3 *normal;

    if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        CopyMatrix(&player->aimMatrix, FIRSTPERSON_GetAimMatrix__FP6PLAYER(player));
    } else if ((player->abilities >> 20) & 1) {
        if (fabsf(player->normal.y) < 0.99f) {
            normal = &player->normal;
            Normalize(normal);
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&player->aimMatrix.right, &player->aimMatrix.up, normal,
                                                  &player->matrix.up, &player->matrix.right);
            CopyVector(&player->aimMatrix.forward, normal);
            SetPoint(&player->aimMatrix.position, &player->matrix.position);
        } else {
            CopyMatrix(&player->aimMatrix, player->moby);
        }
    } else {
        CopyMatrix(&player->aimMatrix, &player->matrix);
    }
}

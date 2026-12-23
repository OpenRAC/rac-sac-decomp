/* Arena4_EnemyAddTowel__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a towel on an enemy by showing its towel mesh. For the player a separate
 * towel is created; two kinds of enemy never wear one.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, int form);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

void Arena4_EnemyAddTowel__FP4Moby(Moby *moby)
{
    if (moby->type->id == 0xE58DCD01 || moby->type->id == 0xF1B2B8B2) {
        return;
    }
    if (moby == g_pActivePlayer->moby) {
        MATRIX4 matrix;

        CopyMatrix(&matrix, &moby->matrix);
        MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x815623F9, 0x815623F9, &matrix, 1);
    } else {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 1, 1);
    }
}

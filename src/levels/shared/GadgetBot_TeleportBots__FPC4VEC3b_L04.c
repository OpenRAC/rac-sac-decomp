/* GadgetBot_TeleportBots__FPC4VEC3b -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the gadget bots to a position, facing the way their controller does.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern Moby *D_L04_00289A14;
extern void GadgetBot_TeleportBots__FPC7MATRIX4bT1(const MATRIX4 *matrix, int snap, int force);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->row[2].x = src->row[2].x;
    dst->row[2].y = src->row[2].y;
    dst->row[2].z = src->row[2].z;
    dst->row[2].w = src->row[2].w;
    dst->row[0].x = src->row[0].x;
    dst->row[0].y = src->row[0].y;
    dst->row[0].z = src->row[0].z;
    dst->row[0].w = src->row[0].w;
    dst->row[1].x = src->row[1].x;
    dst->row[1].y = src->row[1].y;
    dst->row[1].z = src->row[1].z;
    dst->row[1].w = src->row[1].w;
    dst->row[3].x = src->row[3].x;
    dst->row[3].y = src->row[3].y;
    dst->row[3].z = src->row[3].z;
    dst->row[3].w = src->row[3].w;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC3 *pos)
{
    m->row[3].x = pos->x;
    m->row[3].y = pos->y;
    m->row[3].z = pos->z;
}

void GadgetBot_TeleportBots__FPC4VEC3b(const VEC3 *pos, int snap)
{
    if (D_L04_00289A14 != 0) {
        MATRIX4 matrix;

        CopyMatrix(&matrix, &D_L04_00289A14->matrix);
        SetPosition(&matrix, pos);
        GadgetBot_TeleportBots__FPC7MATRIX4bT1(&matrix, snap, 0);
    }
}

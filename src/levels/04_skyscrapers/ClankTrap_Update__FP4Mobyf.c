/* ClankTrap_Update__FP4Mobyf -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Holds Clank in the trap: plays his trapped animation, puts him on the matrix of the
 * trap object and keeps him visible.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct ClankTrapParams {
    Moby *place;                    /* 0x00 */
} ClankTrapParams;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *ClankPlr_GetClankPlayer__Fv(void);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

void ClankTrap_Update__FP4Mobyf(Moby *self, float dt)
{
    ClankTrapParams *params = self->params;
    Moby *clank = ClankPlr_GetClankPlayer__Fv()->moby;

    if (clank) {
        if (MOBY_GetMobyAnim__FPC4Moby(clank) != 0x36)
            MOBY_SnapMobyAnim__FP4MobyUif(clank, 0x36, 0.0f);
        CopyMatrix(&clank->matrix, &params->place->matrix);
        clank->flags &= ~0x20;
        clank->drawFlags = 0x20;
    }
}

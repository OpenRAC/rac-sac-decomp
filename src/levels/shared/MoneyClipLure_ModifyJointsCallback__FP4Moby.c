/* MoneyClipLure_ModifyJointsCallback__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Joint-modify callback for the money clip lure: while the lure is not
 * hidden, copies the active player's 4x4 matrix into the moby's matrix.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA418.c.
 */

typedef struct M {
    float f[16];
} M;

typedef struct Moby {
    M m;                        /* 0x00 */
    unsigned char pad_40[5];    /* 0x40 */
    unsigned char b45;          /* 0x45 */
} Moby;

typedef struct Player {
    unsigned char pad_00[0x3B4];
    M *mtx_3B4;                 /* 0x3B4 */
} Player;

extern Player *g_pActivePlayer;

void MoneyClipLure_ModifyJointsCallback__FP4Moby(Moby *self)
{
    M *src;

    if (self == 0)
        return;
    if (self->b45 != 0)
        return;
    if (g_pActivePlayer == 0)
        return;
    src = g_pActivePlayer->mtx_3B4;
    if (src == 0)
        return;
    self->m.f[8] = src->f[8];
    self->m.f[9] = src->f[9];
    self->m.f[10] = src->f[10];
    self->m.f[11] = src->f[11];
    self->m.f[0] = src->f[0];
    self->m.f[1] = src->f[1];
    self->m.f[2] = src->f[2];
    self->m.f[3] = src->f[3];
    self->m.f[4] = src->f[4];
    self->m.f[5] = src->f[5];
    self->m.f[6] = src->f[6];
    self->m.f[7] = src->f[7];
    self->m.f[12] = src->f[12];
    self->m.f[13] = src->f[13];
    self->m.f[14] = src->f[14];
    self->m.f[15] = src->f[15];
}

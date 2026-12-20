/* PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4 -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the source transform into the player and into the record the player
 * links to, seeds two of the player's direction vectors from the transform and
 * clears the third.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_04BF08.c.
 */
struct Mat {
    float f[16];
};

struct Player {
    struct Mat m_00;         /* 0x000 */
    char pad_40[0xF8 - 0x40];
    float v_F8[3];           /* 0x0F8 */
    char pad_104[0x108 - 0x104];
    float v_108[3];          /* 0x108 */
    char pad_114[0x118 - 0x114];
    float v_118[3];          /* 0x118 */
    char pad_124[0x1D4 - 0x124];
    float f_1D4;             /* 0x1D4 */
    float f_1D8;             /* 0x1D8 */
    int w_1DC;               /* 0x1DC */
    char pad_1E0[0x260 - 0x1E0];
    struct Mat *p_260;       /* 0x260 */
};

static __inline__ void CopyVec(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void ZeroVec(float *d)
{
    d[0] = 0;
    d[1] = 0;
    d[2] = 0;
}

void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(struct Player *p, struct Mat *s)
{
    *p->p_260 = *s;
    p->m_00 = *s;
    p->f_1D4 = s->f[13];
    p->f_1D8 = s->f[13];
    p->w_1DC = 0;
    CopyVec(p->v_F8, &s->f[8]);
    CopyVec(p->v_108, &s->f[8]);
    ZeroVec(p->v_118);
}

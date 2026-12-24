/* DanceRose_CountessRoseOnClank__FP4MobyT0 -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the rose held by the Countess attached to her hand bone. The first
 * update places it in front of Clank and stores its offset from the bone; a
 * rose that is held too long explodes.
 * The retail code stores Clank's position in the rose with the rest of his
 * matrix, then overwrites it before it is read; this is kept.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                         /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 fwd;                           /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

typedef struct RoseState {
    char pad_00[0x8];
    MATRIX4 offset;                     /* 0x08 */
    unsigned char mode;                 /* 0x48 */
    unsigned char exploded;             /* 0x49 */
} RoseState;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0x18];
    RoseState *state;                   /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                         /* 0x260 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                     /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern float D_L07_00299088[3];

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void DanceRose_Explode__FP4Moby(Moby *moby);
extern void DanceRose_UpdateBlink__FP4Moby(Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *mtx, unsigned int bone, int flag, int t);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *m);

static __inline__ void CopyMatrix4(MATRIX4 *out, const MATRIX4 *m)
{
    out->fwd.x = m->fwd.x;
    out->fwd.y = m->fwd.y;
    out->fwd.z = m->fwd.z;
    out->fwd.w = m->fwd.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void DanceRose_CountessRoseOnClank__FP4MobyT0(Moby *countess, Moby *rose)
{
    RoseState *state = rose->state;
    MATRIX4 bone;

    if (state->exploded == 0 && MOBY_GetMobyAnimTime__FPC4Moby(countess) >= 2.8f) {
        DanceRose_Explode__FP4Moby(rose);
    }
    DanceRose_UpdateBlink__FP4Moby(rose);
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(countess, &bone, 4, 1, 0);
    if (state->mode == 4) {
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&rose->matrix, &state->offset, &bone);
    } else {
        MATRIX4 inverse;
        MATRIX4 *clank;

        CopyMatrix4(&rose->matrix, &g_pActivePlayer.player->moby->matrix);
        clank = &g_pActivePlayer.player->moby->matrix;
        AddScaled(&rose->matrix.pos, &clank->pos, &clank->right, D_L07_00299088[0]);
        AddScaled(&rose->matrix.pos, &rose->matrix.pos, &clank->up, D_L07_00299088[1]);
        AddScaled(&rose->matrix.pos, &rose->matrix.pos, &clank->fwd, D_L07_00299088[2]);
        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &bone);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&state->offset, &rose->matrix, &inverse);
        state->mode = 4;
    }
}

/* PlasmaWhip_GetPlayerTransform__FP4MobyP8MATRIX43 -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the part of the movement of the player since the last call that the
 * whip takes over, and remembers where the player is now.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 right;                             /* 0x00 */
    VEC3 forward;                           /* 0x0C */
    VEC3 up;                                /* 0x18 */
    VEC3 pos;                               /* 0x24 */
} MATRIX43;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct WhipState {
    int unk_00;
    unsigned int unk_04_0 : 3;              /* 0x04 */
    unsigned int followExactly : 1;
    unsigned int unk_04_4 : 28;
    char pad_08[0x2A8];
    MATRIX4 lastPlayer;                     /* 0x2B0 */
} WhipState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    WhipState *state;                       /* 0x58 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x00 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX419HintOrthonormalEnum(MATRIX43 *out,
    const MATRIX4 *in, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4PC8MATRIX43(MATRIX43 *out, const MATRIX4 *a,
    const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a,
    const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX43 *a,
    const MATRIX4 *b);
extern void Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(QUAT *out, const MATRIX43 *in);
extern void Quat_Exponent__FP4QUATPC4QUATf(QUAT *out, const QUAT *in, float power);
extern void Quat_ConvertToMatrix__FP8MATRIX43PC4QUAT(MATRIX43 *out, const QUAT *in);

static __inline__ void QuatIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float s)
{
    float x = s * in->x;
    float y = s * in->y;
    float z = s * in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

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

void PlasmaWhip_GetPlayerTransform__FP4MobyP8MATRIX43(Moby *moby, MATRIX43 *out)
{
    WhipState *state = moby->state;
    float moveShare = 0.5f;
    float turnShare = 0.1f;
    MATRIX43 inverse;
    MATRIX43 delta;
    QUAT turn;
    QUAT part;
    MATRIX43 partial;
    PLAYER *player;

    if (state->followExactly) {
        moveShare = 1.0f;
        turnShare = 1.0f;
    }
    VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX419HintOrthonormalEnum(&inverse, &state->lastPlayer, 0);
    player = g_pActivePlayer;
    MatrixMul__FP8MATRIX43PC7MATRIX4PC8MATRIX43(&delta, &player->matrix, &inverse);
    QuatIdentity(&turn);
    QuatIdentity(&part);
    Quat_ConvertFromMatrix__FP4QUATPC8MATRIX43(&turn, &delta);
    Quat_Exponent__FP4QUATPC4QUATf(&part, &turn, turnShare);
    Quat_ConvertToMatrix__FP8MATRIX43PC4QUAT(&partial, &part);
    Scale(&partial.pos, &delta.pos, moveShare);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(out, &inverse, &partial);
    MatrixMul__FP8MATRIX43PC8MATRIX43PC7MATRIX4(out, out, &state->lastPlayer);
    CopyMatrix(&state->lastPlayer, &player->matrix);
}

/* TangleVineWeapon_ModifyJointsCallback__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps an unthrown blossom in the player's hand: its matrix is the hand
 * joint's one turned by a quarter, moved by a fixed offset.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x3B4];
    MATRIX4 *handMatrix;            /* 0x3B4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern VEC3 D_L01_002ADE88;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

void TangleVineWeapon_ModifyJointsCallback__FP4Moby(Moby *self)
{
    if (self != 0 && self->mode == 0) {
        PLAYER *player = g_pActivePlayer;

        if (player != 0 && player->handMatrix != 0) {
            MATRIX4 *hand = player->handMatrix;

            Copy((VEC3 *)&self->matrix.row[1], (VEC3 *)&hand->row[0]);
            Negate((VEC3 *)&self->matrix.row[0], (VEC3 *)&hand->row[1]);
            Copy((VEC3 *)&self->matrix.row[2], (VEC3 *)&hand->row[2]);
            Copy((VEC3 *)&self->matrix.row[3], (VEC3 *)&hand->row[3]);
            self->matrix.row[0].w = 0.0f;
            self->matrix.row[1].w = 0.0f;
            self->matrix.row[2].w = 0.0f;
            self->matrix.row[3].w = 1.0f;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&self->matrix.row[3], &self->matrix,
                                                     &D_L01_002ADE88);
        }
    }
}

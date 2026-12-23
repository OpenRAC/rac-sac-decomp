/* RATCHET_UpdateAttachClank__FP7RATCHET -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places Clank and his second part on Ratchet's back: the attachment bone's
 * matrix is brought into the world and raised by Ratchet's height offset.
 */
typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x3C];
    float heightOffset;             /* 0x2A0 */
    char pad_2A4[0x8EC];
    Moby *clank;                    /* 0xB90 */
    Moby *clankPart;                /* 0xB94 */
} RATCHET;

extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, unsigned char local);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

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

void RATCHET_UpdateAttachClank__FP7RATCHET(RATCHET *self)
{
    MATRIX4 *bone = ANIM_GetBoneMatrix__FPC4MobyUib(self->moby, 5, 1);

    if (bone != 0) {
        MATRIX4 attach = *bone;

        if (self->clank != 0) {
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->clank->matrix, &attach, &self->moby->matrix);
            if (self->clankPart != 0)
                CopyMatrix(&self->clankPart->matrix, &self->clank->matrix);
        }
    }
    if (self->clank != 0)
        self->clank->matrix.row[3].y += self->heightOffset;
    if (self->clankPart != 0)
        self->clankPart->matrix.row[3].y += self->heightOffset;
}

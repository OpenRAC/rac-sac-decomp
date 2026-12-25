/* GCP_AnimPostUpdate__FP16GiantClankPlayer -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the player's matrix to the aim matrix and updates the secondary animation
 * of the right arm.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct GiantClankPlayer {
    MATRIX4 matrix;                 /* 0x000 */
    MATRIX4 aimMatrix;              /* 0x040 */
    char pad_080[0x268 - 0x80];
    unsigned char flag_268 : 1;     /* 0x268 */
} GiantClankPlayer;

extern void SECANIM_CheckbRightArmSecStatus__FP6PLAYERb(GiantClankPlayer *self, int restart);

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

void GCP_AnimPostUpdate__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    CopyMatrix(&self->aimMatrix, &self->matrix);
    SECANIM_CheckbRightArmSecStatus__FP6PLAYERb(self, self->flag_268);
}

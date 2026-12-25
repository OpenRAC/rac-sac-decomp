/* LookDir__17ApeCameraInstanceRC5AVec3 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the camera into the given direction, Y being up. The local matrix
 * is first set to the identity, which the look-at function then overwrites; the
 * matrix it returns is not used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef u128 AVec3;

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct ApeCameraInstance {
    char pad_00[0x10];
    AMtx local;                             /* 0x10 */
} ApeCameraInstance;

extern const AMtx _9AMtxConst$IDENTITY;
extern const AVec3 _10AVec3Const$ZERO;
extern const AVec3 _10AVec3Const$UNIT_Y;
extern AMtx *LookAt__5AMathR4AMtxRC5AVec3N22(AMtx *out, const AVec3 *eye, const AVec3 *target, const AVec3 *up);
extern void Dirty__6ApeObj(ApeCameraInstance *self);

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0];
    u128 r1 = src->row[1];
    u128 r2 = src->row[2];
    u128 r3 = src->row[3];

    dst->row[0] = r0;
    dst->row[1] = r1;
    dst->row[2] = r2;
    dst->row[3] = r3;
}

/* Takes over the orientation of a matrix, the position stays. */
static __inline__ void SetRotation(ApeCameraInstance *self, const AMtx *mtx)
{
    self->local.row[0] = mtx->row[0];
    self->local.row[1] = mtx->row[1];
    self->local.row[2] = mtx->row[2];
    Dirty__6ApeObj(self);
}

void LookDir__17ApeCameraInstanceRC5AVec3(ApeCameraInstance *self, const AVec3 *dir)
{
    AMtx mtx;

    CopyMatrix(&mtx, &_9AMtxConst$IDENTITY);
    LookAt__5AMathR4AMtxRC5AVec3N22(&mtx, &_10AVec3Const$ZERO, dir, &_10AVec3Const$UNIT_Y);
    SetRotation(self, &mtx);
}

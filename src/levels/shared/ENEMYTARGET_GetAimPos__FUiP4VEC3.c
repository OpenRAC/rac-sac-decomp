/* ENEMYTARGET_GetAimPos__FUiP4VEC3 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the point to aim at for a target: its position raised by the aim
 * offset of the record. The address of the record is computed twice.
 */

typedef struct VEC3 {
    float x;   /* 0x00 */
    float y;   /* 0x04 */
    float z;   /* 0x08 */
} VEC3;

typedef struct TargetRec {
    VEC3 pos;              /* 0x00 */
    char pad_0C[0x8];
    float aimOffsetY;      /* 0x14 */
    char pad_18[0x4C];
} TargetRec;               /* 0x64 */

extern TargetRec D_L01_0031AB8C[];

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void GetTargetPos(unsigned int index, VEC3 *out)
{
    CopyVec3(out, &D_L01_0031AB8C[index].pos);
}

void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int index, VEC3 *out)
{
    GetTargetPos(index, out);
    out->y += D_L01_0031AB8C[index].aimOffsetY;
}

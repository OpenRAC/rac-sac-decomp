/* CAMDRIVER_SetBasisUp__FPC4VEC3b -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the up direction the camera turns towards and, if asked, makes it the current
 * one at once.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CamBasis {
    VEC3 goalUp;                    /* 0x00 */
    float blend;                    /* 0x0C */
    VEC3 at;                        /* 0x10 */
    VEC3 up;                        /* 0x1C */
    VEC3 left;                      /* 0x28 */
} CamBasis;

extern CamBasis D_L01_002D5BE4;

extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *at, VEC3 *left, const VEC3 *up,
    const VEC3 *oldLeft, const VEC3 *oldAt);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CAMDRIVER_SetBasisUp__FPC4VEC3b(const VEC3 *up, int snap)
{
    CamBasis *basis = &D_L01_002D5BE4;

    basis->goalUp = *up;
    if (snap) {
        VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(&basis->at, &basis->left, up, &basis->left, &basis->at);
        Copy(&basis->up, up);
        basis->blend = 0.0f;
    }
}

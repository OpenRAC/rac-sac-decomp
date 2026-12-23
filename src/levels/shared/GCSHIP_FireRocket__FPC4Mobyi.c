/* GCSHIP_FireRocket__FPC4Mobyi -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a rocket from one of the launchers of a moby: takes the launcher's
 * bone and offset to world space and starts the rocket there.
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
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct GCS_RocketMount {
    int unk_00;
    unsigned int bone; /* 0x04 */
    VEC3 offset;       /* 0x08 */
} GCS_RocketMount;

extern GCS_RocketMount D_L24_0025C8F0[];
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, unsigned char local);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void GCSHIP_FireRocket__FPC4VEC3(const VEC3 *pos);

static __inline__ void AddVec(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void GCSHIP_FireRocket__FPC4Mobyi(const Moby *moby, int mount)
{
    VEC3 pos;
    const MATRIX4 *bone = ANIM_GetBoneMatrix__FPC4MobyUib(moby, D_L24_0025C8F0[mount].bone, 1);

    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&pos, bone, &D_L24_0025C8F0[mount].offset);
    AddVec(&pos, &pos, (const VEC3 *)&bone->row[3]);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &moby->matrix, &pos);
    GCSHIP_FireRocket__FPC4VEC3(&pos);
}

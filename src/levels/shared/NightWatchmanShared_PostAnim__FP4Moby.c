/* NightWatchmanShared_PostAnim__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the lamp at the arm bone after animation. With the light on it draws
 * the glow card, otherwise the light direction follows the bone.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct WatchmanVars {
    char pad_00[0x08];
    VEC3 spotPos;                           /* 0x08 */
    VEC3 spotDir;                           /* 0x14 */
    VEC3 lampPos;                           /* 0x20 */
    char pad_2C[0x4C];
    unsigned char lightOn;                  /* 0x78 */
} WatchmanVars;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    WatchmanVars *vars;                     /* 0x58 */
} Moby;

extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void NightWatchmanRoot_DrawCard__FP4MobyPC7MATRIX4(Moby *moby, const MATRIX4 *bone);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void NightWatchmanRoot_UpdateSpotlightPos__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void NightWatchmanShared_PostAnim__FP4Moby(Moby *moby)
{
    MATRIX4 bone;
    WatchmanVars *vars = moby->vars;

    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &bone, 13);
    Copy(&vars->lampPos, (const VEC3 *)&bone.row[3]);
    if (vars->lightOn)
        NightWatchmanRoot_DrawCard__FP4MobyPC7MATRIX4(moby, &bone);
    else
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&vars->spotDir, &moby->matrix, (const VEC3 *)&bone.row[1]);
    NightWatchmanRoot_UpdateSpotlightPos__FP4Moby(moby);
}

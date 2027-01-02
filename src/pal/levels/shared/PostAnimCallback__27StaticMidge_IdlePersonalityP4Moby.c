/* PostAnimCallback__27StaticMidge_IdlePersonalityP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Late in the idle animation, draws an electric arc from a bone of the midge to a point
 * fixed on its body, starting the effect the first time.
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
} Moby;

typedef struct Electric_Data Electric_Data;
typedef struct Electric_Config Electric_Config;

typedef struct StaticMidge_IdlePersonality {
    char pad_00[0x1C];
    Electric_Data *electric;        /* 0x1C */
    VEC3 arcStart;                  /* 0x20 */
    VEC3 arcEnd;                    /* 0x2C */
} StaticMidge_IdlePersonality;

extern const VEC3 D_L19_002BC660;
extern const VEC3 D_L19_002BC670;
extern const Electric_Config D_L19_00278C58;
extern const VEC3 G_UpVector;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *matrix, unsigned int bone);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(Electric_Data *data, const Electric_Config *config, const VEC3 *start, const VEC3 *end, const VEC3 *up);
extern void Electric_Update__FP13Electric_Data(Electric_Data *data);

void PostAnimCallback__27StaticMidge_IdlePersonalityP4Moby(StaticMidge_IdlePersonality *self, Moby *moby)
{
    if (MOBY_GetMobyAnimTime__FPC4Moby(moby) > 43.0f * (1.0f / 25.0f)) {
        MATRIX4 bone;

        MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &bone, 28);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->arcStart, &bone, &D_L19_002BC660);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->arcStart, &moby->matrix, &self->arcStart);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->arcEnd, &moby->matrix, &D_L19_002BC670);
        if (self->electric == 0) {
            self->electric = Electric_GetPooledData__Fv();
            Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(self->electric, &D_L19_00278C58, &self->arcStart, &self->arcEnd, &G_UpVector);
        }
        Electric_Update__FP13Electric_Data(self->electric);
    }
}

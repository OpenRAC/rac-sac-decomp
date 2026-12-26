/* SensorDog_PostAnimCallback__FP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the sensor dog's animation translator, draws three red glow cards at points
 * attached to its head bone, then runs its attached effects.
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

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct EffectCallbackManager {
    void *first;
} EffectCallbackManager;

typedef struct SensorDogContent {
    char pad_00[0x1C];
    AnimTranslator translator;      /* 0x01C */
    char pad_84[0x108];
    EffectCallbackManager effects;  /* 0x18C */
} SensorDogContent;

typedef struct Moby {
    char pad_00[0x58];
    SensorDogContent *state;        /* 0x58 */
} Moby;

extern unsigned int D_L01_003B26D4;
extern VEC4 D_L01_002ADB88;
extern VEC4 D_L01_002ADB98;
extern VEC4 D_L01_002ADBA8;
extern void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(AnimTranslator *translator, Moby *moby,
    MATRIX4 *matrix);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone,
    int flag, int flag2);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC4 *out, const MATRIX4 *matrix, const VEC4 *in);
struct DrawObj;
extern struct DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC4 *pos, unsigned int material, float width, float height,
    unsigned int color, int flags, float offset);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void SensorDog_PostAnimCallback__FP4Moby(Moby *self)
{
    MATRIX4 matrix;
    VEC4 left;
    VEC4 middle;
    VEC4 right;
    SensorDogContent *state = self->state;
    float size = 0.15f;
    float offset = 0.3f;

    AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(&state->translator, self, 0);
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &matrix, 0xE, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&left, &matrix, &D_L01_002ADB88);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&middle, &matrix, &D_L01_002ADB98);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&right, &matrix, &D_L01_002ADBA8);
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&left, D_L01_003B26D4, size, size, 0x880000FF, 0, offset);
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&middle, D_L01_003B26D4, size, size, 0x880000FF, 0, offset);
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&right, D_L01_003B26D4, size, size, 0x880000FF, 0, offset);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}

/* GBMidge_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the midge to pieces with its sound, leaves a gadget bot helmet above the
 * place if it carried one, and destroys it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct GBMidgeParams {
    char pad_00[0x48];
    unsigned char dropsHelm;                /* 0x48 */
} GBMidgeParams;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    GBMidgeParams *params;                  /* 0x54 */
} Moby;

extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern int GadgetBotHelm_Spawn__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->left.w = in->left.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

int GBMidge_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source)
{
    GBMidgeParams *params = self->params;

    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0xF29C4C65);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xF29C4C65, 0xF5FCACF5, &self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    if (params->dropsHelm) {
        MATRIX4 helm;

        CopyMatrix(&helm, &self->matrix);
        helm.pos.y += 0.6f;
        GadgetBotHelm_Spawn__FPC7MATRIX4Ui(&helm, 0x7D2E518B);
    }
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    return 0;
}

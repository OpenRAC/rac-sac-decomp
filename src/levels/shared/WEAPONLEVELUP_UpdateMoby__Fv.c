/* WEAPONLEVELUP_UpdateMoby__Fv -- 1036 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the weapon shown on the level-up screen: places it from its pose
 * table entry, applies the fixed turns some gadgets need and then the spin.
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

typedef struct LevelUpWeapon {
    char pad_00[0x48];
    MATRIX4 matrix;                         /* 0x48 */
    char pad_88[4];
    float scale;                            /* 0x8C */
    unsigned short groupMask;               /* 0x90 */
    char pad_92[0x4A];
    unsigned int gadget;                    /* 0xDC */
    int weapon;                             /* 0xE0 */
    unsigned int frames;                    /* 0xE4 */
    unsigned char finished;                 /* 0xE8 */
    char pad_E9[0xB];
    float time;                             /* 0xF4 */
} LevelUpWeapon;

typedef struct LevelUpPose {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float scale;                            /* 0x08 */
    float height;                           /* 0x0C */
    unsigned char turned;                   /* 0x10 */
} LevelUpPose;

extern LevelUpWeapon D_L01_0031B6C0;
extern const LevelUpPose D_L01_00294130[][2];
extern unsigned char D_L01_00254109;
extern const MATRIX4 g_identityMatrix;
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern float D_L01_0025413C;
extern void VEC_ConstructRotXMat4__FP7MATRIX4f(MATRIX4 *rotation, float angle);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *rotation, float angle);
extern void VEC_ConstructRotZMat4__FP7MATRIX4f(MATRIX4 *rotation, float angle);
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

void WEAPONLEVELUP_UpdateMoby__Fv(void)
{
    MATRIX4 base;
    MATRIX4 turn;
    MATRIX4 tilt;
    MATRIX4 spin;

    GADGET_GetCurrentPowerLevel__FUi(D_L01_0031B6C0.gadget);
    D_L01_0025413C += 0.1f;
    CopyMatrix(&D_L01_0031B6C0.matrix, &g_identityMatrix);
    base = g_identityMatrix;
    turn = g_identityMatrix;
    tilt = g_identityMatrix;
    D_L01_0031B6C0.matrix.row[3].x = D_L01_00294130[D_L01_0031B6C0.weapon][D_L01_00254109].x;
    D_L01_0031B6C0.matrix.row[3].y = D_L01_00294130[D_L01_0031B6C0.weapon][D_L01_00254109].y;
    D_L01_0031B6C0.matrix.row[3].z = 10.0f;
    base.row[3].y = D_L01_00294130[D_L01_0031B6C0.weapon][D_L01_00254109].height;
    if (D_L01_00294130[D_L01_0031B6C0.weapon][D_L01_00254109].turned) {
        VEC_ConstructRotZMat4__FP7MATRIX4f(&spin, 1.5707964f);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&base, &base, &spin);
    }
    switch (D_L01_0031B6C0.gadget) {
    case 14:
        turn.row[0].x = -1.0f;
        turn.row[0].y = 0.0f;
        turn.row[0].z = 0.0f;
        turn.row[1].x = 0.0f;
        turn.row[1].y = 0.0f;
        turn.row[1].z = 1.0f;
        turn.row[2].x = 0.0f;
        turn.row[2].y = 1.0f;
        turn.row[2].z = 0.0f;
        break;
    case 15:
        VEC_ConstructRotZMat4__FP7MATRIX4f(&turn, 1.5707964f);
        VEC_ConstructRotXMat4__FP7MATRIX4f(&tilt, 3.7384956f);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&turn, &turn, &tilt);
        break;
    }
    VEC_ConstructRotYMat4__FP7MATRIX4f(&spin, D_L01_0025413C);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&base, &base, &turn);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&base, &base, &spin);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&D_L01_0031B6C0.matrix, &base, &D_L01_0031B6C0.matrix);
}

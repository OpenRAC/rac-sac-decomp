/* SCRNWRENCH_Enter__Fv -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the wrench screen's widget and resets the screen's selection,
 * transforms and cursor effect.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

struct WrenchScreen {
    char pad_00[0x58];
    int power;              /* 0x58 */
    int unk_5C;             /* 0x5C */
    int unk_60;             /* 0x60 */
    char pad_64[0x48];
    int unk_AC;             /* 0xAC */
    MATRIX4 rotation;       /* 0xB0 */
    MATRIX4 transform;      /* 0xF0 */
    tHUDCYCLEFX *cursorFx;  /* 0x130 */
};

extern const MATRIX4 g_identityMatrix;
extern struct WrenchScreen D_L01_003A9B80;
extern tHUDCYCLEFX D_L01_00267100;
extern int g_wrench_wrenchPower;

extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void SCRNWRENCH_InitInfo__Fv(void);
extern void SCRNWRENCH_UpdateMoby__FUi(unsigned int index);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->m[2][0] = src->m[2][0];
    dst->m[2][1] = src->m[2][1];
    dst->m[2][2] = src->m[2][2];
    dst->m[2][3] = src->m[2][3];
    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[0][1];
    dst->m[0][2] = src->m[0][2];
    dst->m[0][3] = src->m[0][3];
    dst->m[1][0] = src->m[1][0];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[1][2];
    dst->m[1][3] = src->m[1][3];
    dst->m[3][0] = src->m[3][0];
    dst->m[3][1] = src->m[3][1];
    dst->m[3][2] = src->m[3][2];
    dst->m[3][3] = src->m[3][3];
}

void SCRNWRENCH_Enter__Fv(void)
{
    HUD_SetWidgetVisibility__FUib(0x31, 1);
    D_L01_003A9B80.cursorFx = &D_L01_00267100;
    D_L01_003A9B80.unk_AC = 0;
    D_L01_003A9B80.unk_5C = 0;
    D_L01_003A9B80.unk_60 = 0;
    CopyMatrix(&D_L01_003A9B80.transform, &g_identityMatrix);
    D_L01_003A9B80.transform.m[3][0] = 0.115f;
    D_L01_003A9B80.transform.m[3][1] = 0.0f;
    D_L01_003A9B80.transform.m[3][2] = 0.0f;
    CopyMatrix(&D_L01_003A9B80.rotation, &g_identityMatrix);
    D_L01_003A9B80.power = g_wrench_wrenchPower;
    SCRNWRENCH_InitInfo__Fv();
    SCRNWRENCH_UpdateMoby__FUi(0);
}

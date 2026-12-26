/* WEAPONLEVELUP_Init__FUi -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the weapon upgrade scene: prepares the weapon model, saves the camera, pauses the sounds and
 * plays the upgrade sound. Goes back to the normal game mode when the model cannot be made.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct LevelUpWeapon {
    char pad_00[0x8C];
    float scale;                    /* 0x8C */
    unsigned short groupMask[0x24]; /* 0x90 */
    int field_D8;                   /* 0xD8 */
    unsigned int modelId;           /* 0xDC */
    int slot;                       /* 0xE0 */
    int field_E4;                   /* 0xE4 */
    unsigned char field_E8;         /* 0xE8 */
    int field_EC;                   /* 0xEC */
    int field_F0;                   /* 0xF0 */
    int field_F4;                   /* 0xF4 */
} LevelUpWeapon;

typedef struct WeaponView {
    int field_00;
    int field_04;
    float scale;                    /* 0x08 */
    int field_0C;
    int field_10;
} WeaponView;

typedef struct Camera {
    char pad_000[0x100];
    AMtx mtx;                       /* 0x100 */
} Camera;

typedef struct McpGlobals {
    char pad_00000[0x1C094];
    Camera *camera;                 /* 0x1C094 */
} McpGlobals;

extern unsigned char D_L01_00254108;
extern unsigned char D_L01_00254109;
extern LevelUpWeapon D_L01_0031B6C0;
extern WeaponView D_L01_00294130[][2];
extern AMtx g_saveCamMtx;
extern McpGlobals *g_pMcpGlobals;
extern unsigned char D_L01_002D7BF0[];
extern int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int flag, unsigned char value, unsigned char mask);
extern void EngineConfig_EnableRenderStaticMeshes__Fb(int enable);
extern int WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi(LevelUpWeapon *weapon, unsigned int gadget, unsigned int level);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int id, int level);
extern void SOUND_PauseAll__Fb(int pause);
extern void SNDSTREAM_Pause__Fb(int pause);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const void *sound, const void *pos, float a, float b, int c, float d, float e, float f);
extern void func_L01_03B018(int index, int kind, int reset);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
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

void WEAPONLEVELUP_Init__FUi(unsigned int gadget)
{
    unsigned int level = GADGET_GetCurrentPowerLevel__FUi(gadget);
    unsigned int i;
    float scale;

    D_L01_00254109 = level - 1 >= 3;
    GLOBAL_SetFlag__FUiUcUc(0x48, 0, 0xFF);
    D_L01_00254108 = 0;
    D_L01_0031B6C0.field_E4 = 0;
    D_L01_0031B6C0.field_D8 = 0;
    EngineConfig_EnableRenderStaticMeshes__Fb(0);
    D_L01_0031B6C0.field_E8 = 0;
    D_L01_0031B6C0.field_EC = 0;
    D_L01_0031B6C0.field_F0 = 0;
    D_L01_0031B6C0.field_F4 = 0;
    CopyMtx(&g_saveCamMtx, &g_pMcpGlobals->camera->mtx);
    if (WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi(&D_L01_0031B6C0, gadget, level - 1)) {
        WEAPON_GetGroupMask__FRUsUii(D_L01_0031B6C0.groupMask, D_L01_0031B6C0.modelId, level - 1);
        scale = 1.0f;
        if (D_L01_00294130[D_L01_0031B6C0.slot][D_L01_00254109].scale != 0.0f) {
            scale = D_L01_00294130[D_L01_0031B6C0.slot][D_L01_00254109].scale;
        }
        D_L01_0031B6C0.scale = scale;
        SOUND_PauseAll__Fb(1);
        SNDSTREAM_Pause__Fb(1);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(D_L01_002D7BF0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        for (i = 0; i < 16; i++) {
            func_L01_03B018(i, level - 1, 0);
        }
    } else {
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    }
}

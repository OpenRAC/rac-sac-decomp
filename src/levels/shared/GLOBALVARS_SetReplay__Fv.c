/* GLOBALVARS_SetReplay__Fv -- 2284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the progress of the game for a replay while keeping the flags and the
 * blocks of data that the player carries over.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct KeptFlags {
    unsigned char flags[24];
} KeptFlags;

typedef struct KeptBlock {
    u128 data[75];
} KeptBlock;

typedef struct GlobalVars {
    char pad_00000[0x4E0];
    unsigned char flags_low[0x7E];  /* 0x004E0, the flag table is 0x400 bytes */
    KeptFlags kept_flags;           /* 0x0055E */
    unsigned char flags_high[0x36A]; /* 0x00576 */
    char pad_008E0[0x20];
    KeptBlock kept_block;           /* 0x00900 */
    char pad_00DB0[0x10];
    unsigned char unk_DC0[0x64];    /* 0x00DC0 */
    char pad_00E24[0x1C];
    unsigned char unk_E40[0x64];    /* 0x00E40 */
    char pad_00EA4[0x1C];
    unsigned char unk_EC0;          /* 0x00EC0 */
    char pad_00EC1[0x3];
    int unk_EC4;                    /* 0x00EC4 */
    char pad_00EC8[0x18];
    int unk_EE0;                    /* 0x00EE0 */
    char pad_00EE4[0xFC7C];
    unsigned char unk_10B60[0x7C00]; /* 0x10B60 */
    unsigned char unk_18760[0xF80]; /* 0x18760 */
    unsigned char unk_196E0[0x1F0]; /* 0x196E0 */
    char pad_198D0[0x10C];
    unsigned char unk_199DC[0x100]; /* 0x199DC */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *ptr;
} GlobalVarsRef;

extern GlobalVarsRef pGV;
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern void *memset(void *dst, int value, u32 size);
extern void GLOBALVARS_CompressedFogInit__Fb(unsigned char enable);
extern void GLOBALVARS_PlayerHasWonGame__Fv(void);

void GLOBALVARS_SetReplay__Fv(void)
{
    int flag_18 = GLOBAL_GetFlag__FUiUc(0x18, 0xFF);
    int flag_19 = GLOBAL_GetFlag__FUiUc(0x19, 0xFF);
    int flag_1A = GLOBAL_GetFlag__FUiUc(0x1A, 0xFF);
    int flag_1B = GLOBAL_GetFlag__FUiUc(0x1B, 0xFF);
    int flag_1C = GLOBAL_GetFlag__FUiUc(0x1C, 0xFF);
    int flag_1D = GLOBAL_GetFlag__FUiUc(0x1D, 0xFF);
    int flag_1E = GLOBAL_GetFlag__FUiUc(0x1E, 0xFF);
    int flag_1F = GLOBAL_GetFlag__FUiUc(0x1F, 0xFF);
    int flag_20 = GLOBAL_GetFlag__FUiUc(0x20, 0xFF);
    int flag_28 = GLOBAL_GetFlag__FUiUc(0x28, 0xFF);
    int flag_29 = GLOBAL_GetFlag__FUiUc(0x29, 0xFF);
    int flag_2A = GLOBAL_GetFlag__FUiUc(0x2A, 0xFF);
    int flag_2B = GLOBAL_GetFlag__FUiUc(0x2B, 0xFF);
    int flag_2C = GLOBAL_GetFlag__FUiUc(0x2C, 0xFF);
    int flag_2D = GLOBAL_GetFlag__FUiUc(0x2D, 0xFF);
    int flag_2E = GLOBAL_GetFlag__FUiUc(0x2E, 0xFF);
    int flag_2F = GLOBAL_GetFlag__FUiUc(0x2F, 0xFF);
    int flag_30 = GLOBAL_GetFlag__FUiUc(0x30, 0xFF);
    int flag_31 = GLOBAL_GetFlag__FUiUc(0x31, 0xFF);
    int flag_32 = GLOBAL_GetFlag__FUiUc(0x32, 0xFF);
    int flag_33 = GLOBAL_GetFlag__FUiUc(0x33, 0xFF);
    int flag_34 = GLOBAL_GetFlag__FUiUc(0x34, 0xFF);
    int flag_35 = GLOBAL_GetFlag__FUiUc(0x35, 0xFF);
    int flag_36 = GLOBAL_GetFlag__FUiUc(0x36, 0xFF);
    int flag_37 = GLOBAL_GetFlag__FUiUc(0x37, 0xFF);
    int flag_38 = GLOBAL_GetFlag__FUiUc(0x38, 0xFF);
    int flag_39 = GLOBAL_GetFlag__FUiUc(0x39, 0xFF);
    int flag_3A = GLOBAL_GetFlag__FUiUc(0x3A, 0xFF);
    int flag_3B = GLOBAL_GetFlag__FUiUc(0x3B, 0xFF);
    int flag_3C = GLOBAL_GetFlag__FUiUc(0x3C, 0xFF);
    int flag_3D = GLOBAL_GetFlag__FUiUc(0x3D, 0xFF);
    int flag_3E = GLOBAL_GetFlag__FUiUc(0x3E, 0xFF);
    int flag_3F = GLOBAL_GetFlag__FUiUc(0x3F, 0xFF);
    int flag_40 = GLOBAL_GetFlag__FUiUc(0x40, 0xFF);
    int flag_41 = GLOBAL_GetFlag__FUiUc(0x41, 0xFF);
    int flag_42 = GLOBAL_GetFlag__FUiUc(0x42, 0xFF);
    int flag_43 = GLOBAL_GetFlag__FUiUc(0x43, 0xFF);
    int flag_44 = GLOBAL_GetFlag__FUiUc(0x44, 0xFF);
    int flag_45 = GLOBAL_GetFlag__FUiUc(0x45, 0xFF);
    int flag_46 = GLOBAL_GetFlag__FUiUc(0x46, 0xFF);
    int flag_47 = GLOBAL_GetFlag__FUiUc(0x47, 0xFF);
    int flag_4B = GLOBAL_GetFlag__FUiUc(0x4B, 0xFF);
    int flag_4C = GLOBAL_GetFlag__FUiUc(0x4C, 0xFF);
    int flag_7C = GLOBAL_GetFlag__FUiUc(0x7C, 0xFF);
    int flag_AA = GLOBAL_GetFlag__FUiUc(0xAA, 0xFF);
    int flag_C4 = GLOBAL_GetFlag__FUiUc(0xC4, 0xFF);
    int flag_CB = GLOBAL_GetFlag__FUiUc(0xCB, 0xFF);
    int flag_CD = GLOBAL_GetFlag__FUiUc(0xCD, 0xFF);
    int flag_CE = GLOBAL_GetFlag__FUiUc(0xCE, 0xFF);
    KeptFlags kept_flags = pGV.ptr->kept_flags;
    unsigned char kept_EE0 = pGV.ptr->unk_EE0;
    KeptBlock kept_block = pGV.ptr->kept_block;

    memset(pGV.ptr->flags_low, 0, 0x400);
    pGV.ptr->kept_flags = kept_flags;

    GLOBAL_SetFlag__FUiUcUc(0x18, flag_18, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x19, flag_19, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x1A, flag_1A, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x1B, flag_1B, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x1C, flag_1C, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x1D, flag_1D, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x1E, flag_1E, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x1F, flag_1F, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x20, flag_20, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x28, flag_28, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x29, flag_29, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x2A, flag_2A, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x2B, flag_2B, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x2C, flag_2C, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x2D, flag_2D, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x2E, flag_2E, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x2F, flag_2F, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x30, flag_30, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x31, flag_31, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x32, flag_32, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x33, flag_33, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x34, flag_34, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x35, flag_35, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x36, flag_36, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x37, flag_37, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x38, flag_38, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x39, flag_39, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x3A, flag_3A, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x3B, flag_3B, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x3C, flag_3C, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x3D, flag_3D, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x3E, flag_3E, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x3F, flag_3F, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x40, flag_40, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x41, flag_41, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x42, flag_42, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x43, flag_43, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x44, flag_44, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x45, flag_45, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x46, flag_46, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x47, flag_47, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x4B, flag_4B, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x4C, flag_4C, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x7C, flag_7C, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0xAA, flag_AA, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0xC4, flag_C4, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0xCB, flag_CB, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0xCD, flag_CD, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0xCE, flag_CE, 0xFF);
    GLOBAL_SetFlag__FUiUcUc(0x4D, 1, 0xFF);

    memset(pGV.ptr->unk_DC0, 0, sizeof(pGV.ptr->unk_DC0));
    memset(pGV.ptr->unk_E40, 0, sizeof(pGV.ptr->unk_E40));
    pGV.ptr->unk_EC0 = 0;
    pGV.ptr->unk_EC4 = 0;
    memset(pGV.ptr->unk_10B60, 0, sizeof(pGV.ptr->unk_10B60));
    memset(pGV.ptr->unk_18760, 0, sizeof(pGV.ptr->unk_18760));
    memset(pGV.ptr->unk_196E0, 0, sizeof(pGV.ptr->unk_196E0));
    memset(pGV.ptr->unk_199DC, 0, sizeof(pGV.ptr->unk_199DC));
    pGV.ptr->unk_EE0 = kept_EE0;
    pGV.ptr->kept_block = kept_block;

    GLOBALVARS_CompressedFogInit__Fb(1);
    GLOBALVARS_PlayerHasWonGame__Fv();
}

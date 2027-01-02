/* GLOBALVARS_Init__FP15tGLOBALVARS_ALLb -- 640 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Resets the saved and temporary game variables to their defaults; the saved
 * part is cleared only on the first start or when a full reset is asked for.
 * The European release also turns the subtitles on for the languages from 7 up and
 * off for the others.
 */

typedef struct MissionSlot {
    int field_00;                           /* 0x00 */
    char pad_04[0x04];
    int field_08;                           /* 0x08 */
    char pad_0C[0x20];
    int field_2C;                           /* 0x2C */
    unsigned char field_30;                 /* 0x30 */
    char pad_31[0x03];
} MissionSlot;

typedef struct tGLOBALVARS_ALL {
    unsigned char initialized;              /* 0x00000 */
    char pad_00001[0x07];
    int unk_08;                             /* 0x00008 */
    int subtitles;                          /* 0x0000C */
    int unk_10;                             /* 0x00010 */
    int unk_14;                             /* 0x00014 */
    int unk_18;                             /* 0x00018 */
    int unk_1C;                             /* 0x0001C */
    int unk_20;                             /* 0x00020 */
    int unk_24;                             /* 0x00024 */
    float unk_28;                           /* 0x00028 */
    float unk_2C;                           /* 0x0002C */
    float unk_30;                           /* 0x00030 */
    float unk_34;                           /* 0x00034 */
    int unk_38;                             /* 0x00038 */
    int unk_3C;                             /* 0x0003C */
    short unk_40;                           /* 0x00040 */
    short unk_42;                           /* 0x00042 */
    int unk_44;                             /* 0x00044 */
    char pad_00048[0x464];
    signed char unk_4AC;                    /* 0x004AC */
    signed char unk_4AD[3][12];             /* 0x004AD */
    signed char unk_4D1;                    /* 0x004D1 */
    signed char unk_4D2;                    /* 0x004D2 */
    char pad_004D3[0x9F9];
    int level;                              /* 0x00ECC */
    int unk_ED0;                            /* 0x00ED0 */
    int unk_ED4;                            /* 0x00ED4 */
    char pad_00ED8[0x08];
    int unk_EE0;                            /* 0x00EE0 */
    char pad_00EE4[0x189EC];
    MissionSlot slots[5];                   /* 0x198D0 */
    int unk_199D4;                           /* 0x199D4 */
    int unk_199D8;                           /* 0x199D8 */
    char pad_199DC[0x2104];
} tGLOBALVARS_ALL;                          /* 0x1BAE0 */

typedef struct GlobalVarsRef { tGLOBALVARS_ALL *vars; } GlobalVarsRef;

typedef struct McpGlobals {
    char pad_00[0x3C];
    unsigned int flags;                       /* 0x3C */
} McpGlobals;

extern GlobalVarsRef pGV;
extern McpGlobals g_McpGlobals;

extern void *memset(void *dst, int value, unsigned int size);
extern void GLOBALVARS_UpdateCurrentLanguage__Fv(void);
extern int GLOBALVARS_IsWholeGameLifetimeInitialized__Fv(void);
extern void GLOBALVARS_RestoreGameToTempSettings__Fv(void);
extern void GADGET_Init__Fv(void);
extern void GLOBALVARS_CompressedFogInit__Fb(int full);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);

static __inline__ int IsRestarted(unsigned long flags)
{
    return (unsigned char)flags & 1;
}

void GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(tGLOBALVARS_ALL *vars, int full)
{
    int i;
    unsigned int row;
    unsigned int column;

    pGV.vars = vars;
    pGV.vars->unk_ED0 = -1;
    GLOBALVARS_UpdateCurrentLanguage__Fv();
    if (GLOBALVARS_IsWholeGameLifetimeInitialized__Fv() && !full)
        return;

    if (!IsRestarted(g_McpGlobals.flags) || full) {
        int kept = pGV.vars->unk_3C;

        memset(pGV.vars, 0, sizeof(tGLOBALVARS_ALL));
        pGV.vars->unk_3C = kept;
    }
    GLOBALVARS_RestoreGameToTempSettings__Fv();
    GADGET_Init__Fv();
    GLOBALVARS_CompressedFogInit__Fb(full);

    pGV.vars->initialized = 1;
    for (i = 0; i < 5; i++) {
        pGV.vars->slots[i].field_2C = 0;
        pGV.vars->slots[i].field_00 = 0;
        pGV.vars->slots[i].field_08 = 0;
        pGV.vars->slots[i].field_30 = 0;
    }
    pGV.vars->level = 1;
    pGV.vars->unk_ED4 = 0;
    pGV.vars->unk_EE0 = 0;
    pGV.vars->unk_199D8 = 0;
    pGV.vars->unk_ED0 = -1;
    pGV.vars->unk_199D4 = 0x440802;
    pGV.vars->unk_08 = 0;
    if (pGV.vars->unk_3C >= 7) {
        pGV.vars->subtitles = 1;
    } else {
        pGV.vars->subtitles = 0;
    }
    pGV.vars->unk_10 = 1;
    pGV.vars->unk_14 = 1;
    pGV.vars->unk_18 = 1;
    pGV.vars->unk_1C = 128;
    pGV.vars->unk_20 = 255;
    pGV.vars->unk_24 = 0;
    pGV.vars->unk_28 = 1.0f;
    pGV.vars->unk_2C = 1.0f;
    pGV.vars->unk_30 = 1.0f;
    pGV.vars->unk_34 = 1.0f;
    pGV.vars->unk_38 = 1;
    pGV.vars->unk_40 = 1;
    pGV.vars->unk_42 = 0;
    pGV.vars->unk_44 = 1;
    GLOBALVARS_ResetBoltMultiplier__Fv();
    pGV.vars->unk_4D2 = 0;
    pGV.vars->unk_4D1 = 0;
    pGV.vars->unk_4AC = 2;
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 12; column++)
            pGV.vars->unk_4AD[row][column] = -1;
    }
}

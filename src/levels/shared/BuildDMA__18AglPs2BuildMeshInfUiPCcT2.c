/* BuildDMA__18AglPs2BuildMeshInfUiPCcT2 -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the VIF packets of a mesh for the shader with the given hash into a
 * temporary buffer and returns their size in quadwords.
 */

struct ApeMemStack;

typedef struct sceVif1Packet {
    unsigned int *current;                  /* 0x00 */
    unsigned int *base;                     /* 0x04 */
    unsigned int *tag;                      /* 0x08 */
    unsigned int *code;                     /* 0x0C */
    unsigned int *direct;                   /* 0x10 */
    unsigned int *gifTag;                   /* 0x14 */
} sceVif1Packet;

typedef struct AglPs2BuildMeshInf {
    void *buffer;                           /* 0x00 */
    sceVif1Packet *packet;                  /* 0x04 */
    char pad_08[0x2C];
    unsigned int numIndices;                /* 0x34 */
    char pad_38[0xC];
    unsigned int firstVert;                 /* 0x44 */
} AglPs2BuildMeshInf;

/* Hashes of the shader names. */
extern unsigned int D_FE_00226A20;
extern unsigned int D_FE_00226A24;
extern unsigned int D_FE_00226A28;
extern unsigned int D_FE_00226A2C;
extern unsigned int D_FE_00226A30;
extern unsigned int D_FE_00226A34;
extern unsigned int D_FE_00226A38;
extern unsigned int D_FE_00226A3C;
extern unsigned int D_FE_00226A40;
extern unsigned int D_FE_00226A44;
extern unsigned int D_FE_00226A48;
extern unsigned int D_FE_00226A4C;

extern struct ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(struct ApeMemStack *self, unsigned int size);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);

extern void sceVif1PkInit(sceVif1Packet *packet, void *base);
extern void sceVif1PkReset(sceVif1Packet *packet);
extern void sceVif1PkTerminate(sceVif1Packet *packet);
extern unsigned int sceVif1PkSize(sceVif1Packet *packet);

extern void StripDegenerateJoins__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketDiffuse__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketDebug__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketPrim__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketSAC_Prop__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketSAC_FastProp__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketSAC_LitProp__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketSAC_EnvMap__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);
extern void BuildPacketSAC_Skinned__18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self);

static __inline__ int IsShader(unsigned int shader, const unsigned int *hash)
{
    return shader == *hash;
}

unsigned int BuildDMA__18AglPs2BuildMeshInfUiPCcT2(AglPs2BuildMeshInf *self, unsigned int shader,
                                                   const char *shaderName, const char *meshName)
{
    sceVif1Packet packet;
    unsigned int size;

    if (IsShader(shader, &D_FE_00226A4C)) {
        return 0;
    }
    StripDegenerateJoins__18AglPs2BuildMeshInf(self);
    self->buffer = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), 0x60000);
    self->packet = &packet;
    sceVif1PkInit(self->packet, self->buffer);
    sceVif1PkReset(self->packet);

    while (self->firstVert < self->numIndices) {
        if (IsShader(shader, &D_FE_00226A20)) {
            BuildPacketDiffuse__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A24)) {
            BuildPacketDebug__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A28)) {
            BuildPacketPrim__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A30)) {
            BuildPacketSAC_Prop__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A34)) {
            BuildPacketSAC_FastProp__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A38)) {
            BuildPacketSAC_LitProp__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A3C) || IsShader(shader, &D_FE_00226A2C)) {
            BuildPacketSAC_EnvMap__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A40)) {
            BuildPacketSAC_Skinned__18AglPs2BuildMeshInf(self);
        } else if (IsShader(shader, &D_FE_00226A44) || IsShader(shader, &D_FE_00226A48)) {
            BuildPacketDiffuse__18AglPs2BuildMeshInf(self);
        }
    }
    sceVif1PkTerminate(self->packet);
    size = sceVif1PkSize(self->packet);
    ApeAlign__H1ZUi_X01Ui_X01(size * 16, 64);
    return size;
}

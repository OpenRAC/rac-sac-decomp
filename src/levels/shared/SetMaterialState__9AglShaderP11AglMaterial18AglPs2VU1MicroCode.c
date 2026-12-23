/* SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the shader's VU1 microcode, downloads the material's textures into VRAM
 * and sets the material's render state on the packet.
 */

typedef struct AglShader AglShader;

typedef struct AglTexture {
    char pad_00[0x38];
    int agx[1];                 /* 0x38 */
} AglTexture;

typedef struct AglMaterial {
    char pad_00[0x14];
    AglTexture *textures[5];    /* 0x14 */
    unsigned char textureCount; /* 0x28 */
} AglMaterial;

#define SPR_PACKET ((void *)0x70000010)

extern unsigned int D_FE_00226900;

extern void aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(void *packet, int code);
extern void aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2(
    void *packet, void *texture, unsigned int *address, unsigned int *end);
extern void aglPs2RenderSetMaterialState__FP13sceVif1PacketP11AglMaterial(void *packet, AglMaterial *material);

void SetMaterialState__9AglShaderP11AglMaterial18AglPs2VU1MicroCode(AglShader *self, AglMaterial *material, int code)
{
    unsigned int address;
    unsigned int end;
    unsigned int i;

    aglPs2VU1LoadCode__FP13sceVif1Packet18AglPs2VU1MicroCode(SPR_PACKET, code);
    address = D_FE_00226900;
    end = 0x000FFD00;
    i = material->textureCount;
    while (--i != 0xFFFFFFFF) {
        aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2(
            SPR_PACKET, material->textures[i]->agx, &address, &end);
    }
    aglPs2RenderSetMaterialState__FP13sceVif1PacketP11AglMaterial(SPR_PACKET, material);
}

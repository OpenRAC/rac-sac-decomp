/* UnhandledIFFCB__13AglTextureMgrRQ23IFF7CReaderPv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF callback for texture chunks nobody handles: reports once that loading
 * is not implemented and gives the texture the default texture's contents.
 */

typedef struct AgxTexture AgxTexture;

typedef struct AglTexture {
    char pad_00[0x38];
    char texture[4]; /* 0x38: AgxTexture */
} AglTexture;

extern AglTexture *ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);
extern AgxTexture *__as__10AgxTextureRC10AgxTexture(AgxTexture *self, const AgxTexture *other);

extern signed char D_FE_002251D8;
extern const char D_FE_001286E0[];
extern const char D_FE_00128700[];
extern const char D_FE_00128748[];
extern const char D_FE_00128790[];

int UnhandledIFFCB__13AglTextureMgrRQ23IFF7CReaderPv(void *reader, void *object)
{
    AglTexture *texture = ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(object, 1);

    if (!D_FE_002251D8) {
        D_FE_002251D8 = 1;
        Printf__6ApeLogPCce(D_FE_001286E0, D_FE_00128700, 70, D_FE_00128748, D_FE_00128790);
    }
    __as__10AgxTextureRC10AgxTexture(
        (AgxTexture *)texture->texture,
        (const AgxTexture *)GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0)->texture);
    return 1;
}

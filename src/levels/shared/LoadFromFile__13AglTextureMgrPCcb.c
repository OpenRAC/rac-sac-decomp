/* LoadFromFile__13AglTextureMgrPCcb -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a texture from a file.  When that fails and the caller allows it,
 * the default texture is returned with an extra reference.
 */

typedef struct AglTexture {
    unsigned short refCount; /* 0x00 */
} AglTexture;

extern void *ReadFile__7ApeFilePCcPUi(const char *name, unsigned int *size);
extern const char *GetExtension__7ApeFilePCc(const char *name);
extern void FreeFile__7ApeFilePv(void *data);
extern AglTexture *LoadFromMem__13AglTextureMgrPCUcUiPCcT3(const unsigned char *data, unsigned int size,
                                                          const char *extension, const char *name);
extern AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);

AglTexture *LoadFromFile__13AglTextureMgrPCcb(const char *name, int useDefault)
{
    unsigned int size;
    AglTexture *texture = 0;
    const unsigned char *data = ReadFile__7ApeFilePCcPUi(name, &size);
    const char *extension;

    if (data != 0) {
        extension = GetExtension__7ApeFilePCc(name);
        texture = LoadFromMem__13AglTextureMgrPCUcUiPCcT3(data, size, extension, name);
        FreeFile__7ApeFilePv((void *)data);
        if (texture != 0) {
            return texture;
        }
    }
    if (useDefault) {
        texture = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0);
        texture->refCount++;
    }
    return texture;
}

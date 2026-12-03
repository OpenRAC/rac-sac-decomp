/* Return the map texture ID, falling back to the default record. */

struct MapTextureFallback {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char prefix[0x2C338];
    const struct MapTextureFallback *fallback;
    unsigned char unknown[0x54];
    int textureId;
};

extern struct DrawObjManager *D_FE_0F4F7C;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_FE_0F4F7C->textureId;

    if (!id)
        id = D_FE_0F4F7C->fallback->textureId;
    return id;
}

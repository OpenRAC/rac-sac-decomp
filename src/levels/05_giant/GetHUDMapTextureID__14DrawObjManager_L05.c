/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x4EBA8];
    const struct TextureRecord *fallback;
    unsigned char reserved4EBAC[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L05_1ECF84;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L05_1ECF84->mapTextureId;

    if (!id)
        id = D_L05_1ECF84->fallback->textureId;
    return id;
}

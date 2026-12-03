/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x4D628];
    const struct TextureRecord *fallback;
    unsigned char reserved4D62C[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L29_267B04;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L29_267B04->mapTextureId;

    if (!id)
        id = D_L29_267B04->fallback->textureId;
    return id;
}

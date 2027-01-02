/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x48EB8];
    const struct TextureRecord *fallback;
    unsigned char reserved48EBC[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L24_20B304;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L24_20B304->mapTextureId;

    if (!id)
        id = D_L24_20B304->fallback->textureId;
    return id;
}

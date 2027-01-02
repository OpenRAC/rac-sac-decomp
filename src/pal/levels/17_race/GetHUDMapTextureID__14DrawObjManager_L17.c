/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x32AB8];
    const struct TextureRecord *fallback;
    unsigned char reserved32ABC[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L17_1E3F04;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L17_1E3F04->mapTextureId;

    if (!id)
        id = D_L17_1E3F04->fallback->textureId;
    return id;
}

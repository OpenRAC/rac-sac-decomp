/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x3B1B8];
    const struct TextureRecord *fallback;
    unsigned char reserved3B1BC[0x3A8];
    int mapTextureId;
};

extern struct DrawObjManager *D_L03_27E784;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L03_27E784->mapTextureId;

    if (!id)
        id = D_L03_27E784->fallback->textureId;
    return id;
}

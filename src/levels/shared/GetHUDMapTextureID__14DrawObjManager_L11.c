/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x223A8];
    const struct TextureRecord *fallback;
    unsigned char reserved223AC[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L11_26DD04;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L11_26DD04->mapTextureId;

    if (!id)
        id = D_L11_26DD04->fallback->textureId;
    return id;
}

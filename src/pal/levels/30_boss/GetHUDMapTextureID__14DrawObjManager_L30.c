/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x556B8];
    const struct TextureRecord *fallback;
    unsigned char reserved556BC[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L30_246C04;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L30_246C04->mapTextureId;

    if (!id)
        id = D_L30_246C04->fallback->textureId;
    return id;
}

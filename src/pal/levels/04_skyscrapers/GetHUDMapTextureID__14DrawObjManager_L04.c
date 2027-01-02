/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x24A38];
    const struct TextureRecord *fallback;
    unsigned char reserved24A3C[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L04_272D84;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L04_272D84->mapTextureId;

    if (!id)
        id = D_L04_272D84->fallback->textureId;
    return id;
}

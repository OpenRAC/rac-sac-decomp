/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x37468];
    const struct TextureRecord *fallback;
    unsigned char reserved3746C[0x54];
    int mapTextureId;
};

extern struct DrawObjManager *D_L02_1FBA84;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L02_1FBA84->mapTextureId;

    if (!id)
        id = D_L02_1FBA84->fallback->textureId;
    return id;
}

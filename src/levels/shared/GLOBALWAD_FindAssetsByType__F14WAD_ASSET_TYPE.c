/* Search the optional overlay archive before the base archive. */

struct WadHeader;

struct WadSet {
    unsigned char prefix[0x40];
    int overlayActive;
    unsigned char gap44[0xC];
    struct WadHeader *base;
    unsigned char gap54[8];
    struct WadHeader *overlay;
};

extern struct WadSet *D_FE_0F06F4;
extern void *WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(
    int type, struct WadHeader *archive);

void *GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(int type)
{
    void *assets = 0;

    if (D_FE_0F06F4->overlayActive)
        assets = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(type, D_FE_0F06F4->overlay);
    if (!assets)
        assets = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(type, D_FE_0F06F4->base);
    return assets;
}

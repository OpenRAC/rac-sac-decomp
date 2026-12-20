/* WAD_FindAssetsByName__FPCc14WAD_ASSET_TYPEP10WAD_HEADER -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up WAD assets of the given type by name: when a WAD header is given,
 * hashes the name case-insensitively and searches by that signature.
 */

typedef struct WAD_HEADER WAD_HEADER;

extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern void *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(unsigned int sig, int type, WAD_HEADER *hdr);

void *WAD_FindAssetsByName__FPCc14WAD_ASSET_TYPEP10WAD_HEADER(const char *name, int type, WAD_HEADER *hdr)
{
    if (hdr == 0) {
        return 0;
    }
    return WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(SIG_CalcCaseInsensitiveSignature__FPCc(name), type, hdr);
}

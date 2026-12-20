/* LOADER_LoadSoundBanks__FP10WAD_HEADER -- 140 bytes. FE.REL 0x062FC0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 7 of 35 words differ.
 * The instruction shape, loops and branches match retail. Only the call
 * words differ, because the attempt refers to the callees by unmangled
 * names while retail's calls resolve to local, mangled symbols that are not
 * exported by the compiled module, so the call targets cannot bind.
 * Mismatch class is symbol and relocation naming, not code generation.
 *
 * If the sound system is up, loads every sound-bank asset from the level
 * WAD and then every one from the global WAD, advancing through each list
 * with the next-asset call.
 *
 * Reopen when the callees can be declared with their mangled retail symbol
 * names (for example SOUND_IsUp__Fv) and bound as local module symbols,
 * which needs evidence of how the other placements resolve these callees.
 */
struct WAD_HEADER;
struct WAD_FILE_HEADER;

extern int SOUND_IsUp(void);
extern struct WAD_FILE_HEADER *WAD_FindAssetsByType(int type, struct WAD_HEADER *wad);
extern struct WAD_FILE_HEADER *GLOBALWAD_FindAssetsByType(int type);
extern struct WAD_FILE_HEADER *WAD_NextAssetByType(struct WAD_FILE_HEADER *asset);
extern void LLSOUND_LoadBank(struct WAD_FILE_HEADER *asset);

void LOADER_LoadSoundBanks__FP10WAD_HEADER(struct WAD_HEADER *wad)
{
    struct WAD_FILE_HEADER *asset;

    if (SOUND_IsUp()) {
        asset = WAD_FindAssetsByType(4, wad);
        while (asset != 0) {
            LLSOUND_LoadBank(asset);
            asset = WAD_NextAssetByType(asset);
        }
        asset = GLOBALWAD_FindAssetsByType(4);
        while (asset != 0) {
            LLSOUND_LoadBank(asset);
            asset = WAD_NextAssetByType(asset);
        }
    }
}

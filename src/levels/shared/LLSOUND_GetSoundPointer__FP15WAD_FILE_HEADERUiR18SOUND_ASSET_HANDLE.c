/* LLSOUND_GetSoundPointer__FP15WAD_FILE_HEADERUiR18SOUND_ASSET_HANDLE -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the sound asset handle of the bank file header, through the
 * level instance's world.
 *
 * Adapted from src/levels/shared/EndLoad__12ApeLevelInst.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

struct ApeWorld;

struct ApeLevelInst {
    struct ApeWorld *world;
};

extern void LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(struct ApeWorld *world);

void LLSOUND_GetSoundPointer__FP15WAD_FILE_HEADERUiR18SOUND_ASSET_HANDLE(struct ApeLevelInst *instance)
{
    LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(instance->world);
}

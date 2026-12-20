/* GCSSOUND_Stop__FP15GCSSOUND_Handle -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the positional sound held by a sound handle, unless the handle is
 * already invalid, and resets the handle to the invalid value.
 */

struct GCSSOUND_Handle {
    char pad_00[8];
    unsigned int sound;       /* 0x08 */
};

extern unsigned int G_invalidSoundHandle;
extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int flag);

void GCSSOUND_Stop__FP15GCSSOUND_Handle(struct GCSSOUND_Handle *handle)
{
    if (handle->sound != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(handle->sound, 1);
        handle->sound = G_invalidSoundHandle;
    }
}

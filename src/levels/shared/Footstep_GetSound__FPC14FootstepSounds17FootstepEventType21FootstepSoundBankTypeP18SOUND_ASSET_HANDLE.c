/* Footstep_GetSound__FPC14FootstepSounds17FootstepEventType21FootstepSoundBankTypeP18SOUND_ASSET_HANDLE -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the sound of a footstep event from the given surface bank. The first
 * six events share three sounds in pairs. Returns 0 for an unknown event.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct FootstepSounds {
    SOUND_ASSET_HANDLE sounds[12][6];
} FootstepSounds;


static __inline__ int IsSingleEvent(int event)
{
    return event >= 6;
}

int Footstep_GetSound__FPC14FootstepSounds17FootstepEventType21FootstepSoundBankTypeP18SOUND_ASSET_HANDLE(
    const FootstepSounds *self, int event, int bank, SOUND_ASSET_HANDLE *out)
{
    const SOUND_ASSET_HANDLE *sounds;
    int index;

    if (event < 9) {
        sounds = self->sounds[bank];
        if (IsSingleEvent(event))
            index = event - 3;
        else
            index = event / 2;
        *out = sounds[index];
        return 1;
    }
    return 0;
}

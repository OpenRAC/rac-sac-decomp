/* SNDSTREAM_StopAll__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the FMOD channel of each of the five sound stream slots that has
 * one, then clears the channel and the sound of the slot.
 */

struct SndStreamLoader {
    int sound;                  /* 0x00 */
    void *channel;              /* 0x04 */
    char pad_08[0x1C];
};

extern struct SndStreamLoader D_FE_00141478[];
extern int stop__Q24FMOD7Channel(void *channel);

void SNDSTREAM_StopAll__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (D_FE_00141478[i].channel != 0) {
            stop__Q24FMOD7Channel(D_FE_00141478[i].channel);
            D_FE_00141478[i].channel = 0;
        }
        D_FE_00141478[i].sound = 0;
    }
}

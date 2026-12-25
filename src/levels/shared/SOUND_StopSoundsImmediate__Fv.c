/* SOUND_StopSoundsImmediate__Fv -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops every stream loader and all 64 channels at once, then clears the maps of used
 * slots and the paused flag. The sound pointer of a loader is tested before it is
 * cleared, although clearing it always would do the same. The results of the calls that
 * look up and stop a channel are not used.
 */

typedef struct FMOD_System FMOD_System;
typedef struct FMOD_Channel FMOD_Channel;

struct SndStreamLoader {
    void *sound;                    /* 0x00 */
    FMOD_Channel *channel;          /* 0x04 */
    char pad_08[0x1C];
};

extern struct SndStreamLoader D_FE_00141478[5];
extern unsigned int D_FE_00141530[2];    /* slots in use */
extern unsigned int D_FE_00141538[2];    /* slots still to be stopped */
extern unsigned char D_FE_000F4E1D;

extern FMOD_System *SOUND_GetSystem__Fv(void);
extern int stop__Q24FMOD7Channel(FMOD_Channel *channel);
extern int getChannel__Q24FMOD6SystemiPPQ24FMOD7Channel(FMOD_System *system, int index, FMOD_Channel **channel);
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void StopLoader(struct SndStreamLoader *loader)
{
    if (loader->channel != 0) {
        stop__Q24FMOD7Channel(loader->channel);
        loader->channel = 0;
    }
    if (loader->sound != 0) {
        loader->sound = 0;
    }
}

void SOUND_StopSoundsImmediate__Fv(void)
{
    FMOD_System *system = SOUND_GetSystem__Fv();

    if (system != 0) {
        unsigned int slot;
        int i;

        for (slot = 0; slot < 5; slot++) {
            StopLoader(&D_FE_00141478[slot]);
        }
        for (i = 0; i < 64; i++) {
            FMOD_Channel *channel;

            getChannel__Q24FMOD6SystemiPPQ24FMOD7Channel(system, i, &channel);
            stop__Q24FMOD7Channel(channel);
        }
    }
    memset(D_FE_00141530, 0, sizeof(D_FE_00141530));
    memset(D_FE_00141538, 0, sizeof(D_FE_00141538));
    D_FE_000F4E1D = 0;
}

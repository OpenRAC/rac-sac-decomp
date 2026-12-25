/* SOUND_IsDone__FUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the channel of a sound slot has stopped playing. The null slot is
 * always done.
 */

/* One sound channel slot; handles count from one, slot 0 is the null slot. */
struct SoundSlot {
    char pad_00[0x08];
    struct FMOD_Channel *channel;   /* 0x08 */
    void (*callback)(unsigned int); /* 0x0C */
    void *userPointer;              /* 0x10 */
    unsigned int userData0;         /* 0x14 */
    unsigned int userData1;         /* 0x18 */
};

extern struct SoundSlot D_FE_0014152C[];

extern int isPlaying__Q24FMOD7ChannelPb(struct FMOD_Channel *channel, unsigned char *playing);

int SOUND_IsDone__FUi(unsigned int id)
{
    if (id != 0) {
        struct SoundSlot *slot = &D_FE_0014152C[id];
        unsigned char playing = 0;

        isPlaying__Q24FMOD7ChannelPb(slot->channel, &playing);
        return playing ^ 1;
    }
    return 1;
}

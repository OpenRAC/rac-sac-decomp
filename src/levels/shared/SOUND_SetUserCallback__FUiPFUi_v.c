/* SOUND_SetUserCallback__FUiPFUi_v -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the user callback of a sound slot.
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

void SOUND_SetUserCallback__FUiPFUi_v(unsigned int id, void (*callback)(unsigned int))
{
    if (id != 0) {
        struct SoundSlot *slot = &D_FE_0014152C[id];

        slot->callback = callback;
    }
}

/* SOUND_SetUserData__FUiPvUiUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores a user pointer and two user values in a sound slot.
 */

/* One sound channel slot. Handles count from one, so the array is addressed from one
 * slot before its first element; handle 0 means no sound and is never looked up. */
struct SoundSlot {
    char pad_00[0x08];
    struct FMOD_Channel *channel;   /* 0x08 */
    void (*callback)(unsigned int); /* 0x0C */
    void *userPointer;              /* 0x10 */
    unsigned int userData0;         /* 0x14 */
    unsigned int userData1;         /* 0x18 */
};

extern struct SoundSlot D_FE_0014152C[];

void SOUND_SetUserData__FUiPvUiUi(unsigned int id, void *pointer, unsigned int data0, unsigned int data1)
{
    if (id != 0) {
        struct SoundSlot *slot = &D_FE_0014152C[id];

        slot->userPointer = pointer;
        slot->userData0 = data0;
        slot->userData1 = data1;
    }
}

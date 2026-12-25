/* SOUND_GetUserData__FUiPPvRUiT2 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the user pointer and the two user values of a sound slot. The outputs are
 * cleared first and stay zero for the null slot.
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

void SOUND_GetUserData__FUiPPvRUiT2(unsigned int id, void **pointer, unsigned int *data0, unsigned int *data1)
{
    *pointer = 0;
    *data0 = 0;
    *data1 = 0;
    if (id != 0) {
        struct SoundSlot *slot = &D_FE_0014152C[id];

        *pointer = slot->userPointer;
        *data0 = slot->userData0;
        *data1 = slot->userData1;
    }
}

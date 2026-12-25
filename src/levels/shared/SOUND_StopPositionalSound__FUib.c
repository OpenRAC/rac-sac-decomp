/* SOUND_StopPositionalSound__FUib -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the channel of a looping positional sound. The slot is cleared and freed
 * when the channel stopped, and marked in a second bit map otherwise. The second
 * parameter is not used.
 */

typedef struct {
    unsigned int flags;             /* 0x00; bit 0 = looping */
} SoundDef;

struct SoundSlot {
    int unk_00;                     /* 0x00 */
    SoundDef *def;                  /* 0x04 */
    void *channel;                  /* 0x08 */
    void (*callback)(unsigned int); /* 0x0C */
    void *userPointer;              /* 0x10 */
    unsigned int userData0;         /* 0x14 */
    unsigned int userData1;         /* 0x18 */
};

extern struct SoundSlot D_FE_00141548[];
extern unsigned int D_FE_00141530[2];    /* slots in use */
extern unsigned int D_FE_00141538[2];    /* slots still to be stopped */
extern int stop__Q24FMOD7Channel(void *channel);

static __inline__ void SetBit(unsigned int *bits, unsigned int index)
{
    bits[index >> 5] |= 1 << (index & 31);
}

static __inline__ void ClearBit(unsigned int *bits, unsigned int index)
{
    bits[index >> 5] &= ~(1 << (index & 31));
}

static __inline__ void ClearSlot(struct SoundSlot *slot)
{
    slot->unk_00 = 0;
    slot->def = 0;
    slot->callback = 0;
    slot->userPointer = 0;
    slot->userData0 = 0;
    slot->userData1 = 0;
}

void SOUND_StopPositionalSound__FUib(unsigned int id, int unused)
{
    if (id != 0) {
        unsigned int index = id - 1;
        struct SoundSlot *slot = &D_FE_00141548[index];

        if (slot->def != 0 && (slot->def->flags & 1)) {
            if (stop__Q24FMOD7Channel(slot->channel) == 0) {
                ClearBit(D_FE_00141530, index);
                ClearSlot(slot);
            } else {
                SetBit(D_FE_00141538, index);
            }
        }
    }
}

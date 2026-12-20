/* SOUND_StopLoopingSoundsWithUserPointer__FPvi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the 64 positional sound slots and stops every slot whose user pointer
 * matches; a nonzero flag mask further restricts the stop to slots whose flags
 * overlap the mask.
 */

struct SoundSystem;

typedef struct SoundSlot {
    unsigned char pad_00[0x10];  /* 0x00 */
    void *user;                  /* 0x10 */
    int flags;                   /* 0x14 */
    unsigned char pad_18[0x4];   /* 0x18 */
} SoundSlot;                     /* size 0x1C */

extern struct SoundSystem *SOUND_GetSystem__Fv(void);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int immediate);
extern SoundSlot D_FE_00141548[];

void SOUND_StopLoopingSoundsWithUserPointer__FPvi(void *user, int flags)
{
    if (SOUND_GetSystem__Fv() != 0) {
        unsigned int i;

        for (i = 0; i < 64; i++) {
            SoundSlot *slot = &D_FE_00141548[i];

            if (slot->user == user && (flags == 0 || (slot->flags & flags))) {
                SOUND_StopPositionalSound__FUib(i + 1, 0);
            }
        }
    }
}

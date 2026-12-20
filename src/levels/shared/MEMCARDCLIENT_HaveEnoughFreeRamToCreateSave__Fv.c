/* MEMCARDCLIENT_HaveEnoughFreeRamToCreateSave__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the memory card has enough free space to create a save:
 * the two free-space words of the card state must be valid and the first
 * must not be below the second, unless a saved game already exists.
 */

typedef struct {
    char pad_00[0xD0];
    unsigned int freeA;         /* 0xD0 */
    unsigned int freeB;         /* 0xD4 */
} MemcardState;

extern MemcardState *D_FE_00108AC8;
extern int MEMCARDCLIENT_HasSavedGame__Fb(int flag);

int MEMCARDCLIENT_HaveEnoughFreeRamToCreateSave__Fv(void)
{
    MemcardState *s = D_FE_00108AC8;

    if (s == 0) {
        return 0;
    }
    if (s->freeA == 0xFFFFFFFF) {
        return 0;
    }
    if (s->freeB == 0xFFFFFFFF) {
        return 0;
    }
    if (MEMCARDCLIENT_HasSavedGame__Fb(1)) {
        return 1;
    }
    return D_FE_00108AC8->freeA >= D_FE_00108AC8->freeB;
}

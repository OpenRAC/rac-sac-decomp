/* Remove__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUi -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the entry with the given key by shifting the entries after it
 * down one slot, then decrements the count. Does nothing when the key is
 * not present.
 */

struct MapEntry {
    unsigned int key;           /* 0x00 */
    void *value;                /* 0x04 */
};

struct ApeBinMap {
    unsigned short count;       /* 0x00 */
    unsigned short capacity;    /* 0x02 */
    unsigned char unknown[0x0C];
    struct MapEntry *items;     /* 0x10 */
    int flags;                  /* 0x14 */
};

extern int FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUi(struct ApeBinMap *self,
                                                            const unsigned int *key);

void Remove__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUi(struct ApeBinMap *self, const unsigned int *key)
{
    int index;

    index = FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUi(self, key);
    if (index < 0)
        return;
    if (self->count >= 2) {
        while (index < self->count - 1) {
            self->items[index].key = self->items[index + 1].key;
            self->items[index].value = self->items[index + 1].value;
            index++;
        }
    }
    self->count--;
}

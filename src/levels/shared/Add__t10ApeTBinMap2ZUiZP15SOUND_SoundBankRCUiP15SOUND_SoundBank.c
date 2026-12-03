/* Add an entry and mark the sorted map dirty. */

struct MapEntry {
    unsigned int key;
    void *value;
};

struct ApeBinMap {
    unsigned short count;
    unsigned short capacity;
    unsigned char unknown[0x0C];
    struct MapEntry *items;
    int flags;
};

extern void Grow__t10ApeTBinMap2ZUiZP15SOUND_SoundBankUs(struct ApeBinMap *self,
                                                       unsigned short capacity);

void Add__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiP15SOUND_SoundBank(
    struct ApeBinMap *self, const unsigned int *key, void *value)
{
    if (self->count == self->capacity)
        Grow__t10ApeTBinMap2ZUiZP15SOUND_SoundBankUs(self, 2 * self->capacity);
    self->items[self->count].key = *key;
    self->items[self->count].value = value;
    ++self->count;
    self->flags |= 1;
}

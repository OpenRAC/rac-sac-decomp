/* SOUND_UnloadBank__FUi -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases every sound of the bank with the given name hash, takes the bank out of
 * the bank map and frees its memory when the bank owns it. Returns 0 when no such
 * bank is loaded. The results of the sound releases are not used.
 */

typedef struct FMOD_Sound FMOD_Sound;

typedef struct SoundEntry {
    unsigned int id;            /* 0x00 */
    FMOD_Sound *sound;          /* 0x04 */
} SoundEntry;

typedef struct SOUND_SoundBank {
    char pad_00[0x12];
    unsigned short flags;       /* 0x12 */
    char pad_14[0x10];
    unsigned int soundCount;    /* 0x24 */
    SoundEntry *sounds;         /* 0x28 */
} SOUND_SoundBank;

typedef struct MapEntry {
    unsigned int key;           /* 0x00 */
    SOUND_SoundBank *value;     /* 0x04 */
} MapEntry;

typedef struct BankMap {
    unsigned short count;       /* 0x00 */
    unsigned short capacity;    /* 0x02 */
    char pad_04[0x0C];
    MapEntry *items;            /* 0x10 */
    int flags;                  /* 0x14 */
    int field_18;               /* 0x18 */
    int last;                   /* 0x1C */
} BankMap;

extern BankMap D_FE_0013F9E0;
extern int FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiRi(BankMap *map, const unsigned int *key, int *last);
extern void Remove__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUi(BankMap *map, const unsigned int *key);
extern int release__Q24FMOD5Sound(FMOD_Sound *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

static __inline__ SOUND_SoundBank *GetBank(BankMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiRi(map, key, &map->last);
    if (i == -1) {
        return 0;
    }
    map->last = i;
    return map->items[i].value;
}

int SOUND_UnloadBank__FUi(unsigned int id)
{
    SOUND_SoundBank *bank = GetBank(&D_FE_0013F9E0, &id);
    unsigned int i;

    if (bank == 0) {
        return 0;
    }
    for (i = 0; i < bank->soundCount; i++) {
        SoundEntry *entry = &bank->sounds[i];

        if (entry->sound != 0) {
            release__Q24FMOD5Sound(entry->sound);
        }
    }
    Remove__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUi(&D_FE_0013F9E0, &id);
    if (bank->flags & 0x8000) {
        _Free__6ApeMemPv10ApeMemPool(bank, 0);
    }
    return 1;
}

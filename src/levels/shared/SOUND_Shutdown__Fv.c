/* SOUND_Shutdown__Fv -- 744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops every sound, releases the loaded sound banks, the open streams and the
 * channel groups, empties the sound tables, then restarts the sound system.
 */

typedef struct System System;
typedef struct ChannelGroup ChannelGroup;
typedef struct Sound Sound;

typedef struct SoundEntry {
    unsigned int flags;                     /* 0x00 */
    Sound *sound;                           /* 0x04 */
} SoundEntry;

typedef struct SOUND_SoundBank {
    char pad_00[0x12];
    unsigned short flags;                   /* 0x12 */
    char pad_14[0x10];
    unsigned int soundCount;                /* 0x24 */
    SoundEntry *sounds;                     /* 0x28 */
} SOUND_SoundBank;

typedef struct HashPair {
    unsigned int key;
    SOUND_SoundBank *value;
} HashPair;

typedef struct HashMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    char pad_04[0xC];
    HashPair *entries;                      /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int unk_18;                             /* 0x18 */
    int current;                            /* 0x1C */
} HashMap;

extern void SOUND_StopSoundsImmediate__Fv(void);
extern System *SOUND_GetSystem__Fv(void);
extern void Sort__t10ApeTBinMap2ZUiZP15SOUND_SoundBank(HashMap *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
extern int release__Q24FMOD5Sound(Sound *self);
extern int release__Q24FMOD12ChannelGroup(ChannelGroup *self);
extern int close__Q24FMOD6System(System *self);
extern int init__Q24FMOD6SystemiUiPv(System *self, int maxChannels, unsigned int flags, void *driverData);
extern HashMap fasndVOSigTable;
extern HashMap fasndOperaSigTable;
extern HashMap fasndLevelStreamSigTable;
extern HashMap D_FE_0013F9E0;               /* the loaded sound banks */
extern Sound *D_FE_00141C58;
extern Sound *D_FE_00141C5C;
extern Sound *D_FE_00141C60;
extern Sound *D_FE_00141C64;
extern Sound *D_FE_00141C68;
extern ChannelGroup *D_FE_00141C48;
extern ChannelGroup *D_FE_00141C4C;
extern ChannelGroup *D_FE_00141C50;
extern ChannelGroup *D_FE_00141C54;
extern unsigned char D_FE_000F4E1C;
extern unsigned char D_FE_000F4E1D;

static __inline__ void Clear(HashMap *self)
{
    self->count = 0;
    self->current = 0;
}

static __inline__ void Begin(HashMap *self)
{
    self->current = 0;
    Sort__t10ApeTBinMap2ZUiZP15SOUND_SoundBank(self);
}

static __inline__ int AtEnd(const HashMap *self)
{
    return self->current >= self->count;
}

static __inline__ SOUND_SoundBank *Current(HashMap *self)
{
    if (self->current < self->count) {
        Sort__t10ApeTBinMap2ZUiZP15SOUND_SoundBank(self);
        return self->entries[self->current].value;
    }
    return 0;
}

static __inline__ void Next(HashMap *self)
{
    if (self->current < self->count) {
        self->current++;
    }
}

static __inline__ void ReleaseBank(SOUND_SoundBank *bank)
{
    unsigned int i;

    for (i = 0; i < bank->soundCount; i++) {
        SoundEntry *entry = &bank->sounds[i];

        if (entry->sound != 0) {
            release__Q24FMOD5Sound(entry->sound);
        }
    }
    if (bank->flags & 0x8000) {
        _Free__6ApeMemPv10ApeMemPool(bank, 0);
    }
}

void SOUND_Shutdown__Fv(void)
{
    System *system;

    SOUND_StopSoundsImmediate__Fv();
    Clear(&fasndVOSigTable);
    Clear(&fasndOperaSigTable);
    Clear(&fasndLevelStreamSigTable);
    for (Begin(&D_FE_0013F9E0); !AtEnd(&D_FE_0013F9E0); Next(&D_FE_0013F9E0)) {
        ReleaseBank(Current(&D_FE_0013F9E0));
    }
    if (D_FE_00141C5C != 0) {
        release__Q24FMOD5Sound(D_FE_00141C5C);
        D_FE_00141C5C = 0;
    }
    if (D_FE_00141C58 != 0) {
        release__Q24FMOD5Sound(D_FE_00141C58);
        D_FE_00141C58 = 0;
    }
    if (D_FE_00141C60 != 0) {
        release__Q24FMOD5Sound(D_FE_00141C60);
        D_FE_00141C60 = 0;
    }
    if (D_FE_00141C64 != 0) {
        release__Q24FMOD5Sound(D_FE_00141C64);
        D_FE_00141C64 = 0;
    }
    if (D_FE_00141C68 != 0) {
        release__Q24FMOD5Sound(D_FE_00141C68);
        D_FE_00141C68 = 0;
    }
    Clear(&D_FE_0013F9E0);
    if (D_FE_00141C48 != 0) {
        release__Q24FMOD12ChannelGroup(D_FE_00141C48);
        D_FE_00141C48 = 0;
    }
    if (D_FE_00141C4C != 0) {
        release__Q24FMOD12ChannelGroup(D_FE_00141C4C);
        D_FE_00141C4C = 0;
    }
    if (D_FE_00141C50 != 0) {
        release__Q24FMOD12ChannelGroup(D_FE_00141C50);
        D_FE_00141C50 = 0;
    }
    if (D_FE_00141C54 != 0) {
        release__Q24FMOD12ChannelGroup(D_FE_00141C54);
        D_FE_00141C54 = 0;
    }
    system = SOUND_GetSystem__Fv();
    if (system != 0) {
        close__Q24FMOD6System(system);
        init__Q24FMOD6SystemiUiPv(system, 64, 0xB0004, 0);
    }
    D_FE_000F4E1C = 0;
    D_FE_000F4E1D = 0;
}

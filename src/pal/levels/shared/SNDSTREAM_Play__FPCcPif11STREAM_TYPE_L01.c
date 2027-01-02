/* SNDSTREAM_Play__FPCcPif11STREAM_TYPE -- 1344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SOUNDDATA_GetSoundIndex__FUiUiUi_L01.c.
 *
 * Prepares the stream instance of the given type to play a named asset: finds the track
 * of the asset in the sound bank of that type, stops what the instance was playing and
 * resets its volume and state. Returns the instance, or 0 when the track is not found.
 */

typedef struct HashPair {
    unsigned int key;
    unsigned int value;
} HashPair;

/* Sorted map from a name hash to a track; it remembers the index of the last entry found. */
typedef struct HashMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    HashPair *entries;                      /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
    int last;                               /* 0x1C */
} HashMap;

typedef struct System System;
typedef struct Sound Sound;

typedef struct SoundStreamInstance {
    Sound *sound;                           /* 0x00 */
    void *channel;                          /* 0x04 */
    int unk_08;                             /* 0x08 */
    float volume;                           /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    int unk_18;                             /* 0x18 */
    unsigned int type : 3;                  /* 0x1C */
    unsigned int flag3 : 1;
    unsigned int active : 1;
    unsigned int unk_1C_5 : 11;
    unsigned int unk_1E : 16;
    int unk_20;                             /* 0x20 */
} SoundStreamInstance;

extern System *SOUND_GetSystem__Fv(void);
extern int GLOBALVARS_GetCurrentLanguage__Fv(void);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern int FindIndex__t10ApeTBinMap2ZUiZUiRCUiRi(const HashMap *map, const unsigned int *key, int *last);
extern int SNDSTREAM_StopInstance__FP19SoundStreamInstance(SoundStreamInstance *instance);
extern const char *MakeDeviceName__10ApePs2FilePCc(const char *name);
extern int getSubSound__Q24FMOD5SoundiPPQ24FMOD5Sound(Sound *sound, int index, Sound **subSound);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern int G_levelId;
extern const char *g_main_LevelName[];
extern HashMap fasndLevelStreamSigTable;
extern HashMap fasndVOSigTable;
extern HashMap fasndOperaSigTable;
extern SoundStreamInstance D_L01_00326700[5];
extern const char *const D_L01_002550A0[];
extern const char *const D_L01_00255148[];
extern const char D_L01_00298740[];
extern const char D_L01_00298760[];
extern const char D_L01_00298BB8[];
extern const char D_L01_00298BC0[];
extern const char D_L01_00298C40[];
extern Sound *D_L01_00326EE0;
extern Sound *D_L01_00326EE4;
extern Sound *D_L01_00326EE8;
extern Sound *D_L01_00326EEC;
extern Sound *D_L01_00326EF0;

static __inline__ unsigned char HasHash(HashMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZUiRCUiRi(map, key, &map->last);
    if (i < 0) {
        return 0;
    }
    map->last = i;
    return 1;
}

static __inline__ unsigned int GetHash(HashMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZUiRCUiRi(map, key, &map->last);
    if (i == -1) {
        return 0;
    }
    map->last = i;
    return map->entries[i].value;
}

SoundStreamInstance *SNDSTREAM_Play__FPCcPif11STREAM_TYPE(const char *name, int *handle, float volume, int type)
{
    if (SOUND_GetSystem__Fv() != 0) {
        SoundStreamInstance *instance = &D_L01_00326700[type];
        Sound *bank = 0;
        const char *fileName = 0;
        int track = -1;
        int language = GLOBALVARS_GetCurrentLanguage__Fv();
        unsigned int key = 0;

        language = (language > 12) ? 0 : language;
        switch (type) {
        case 0:
            fileName = Make__9ApeStringPCce(D_L01_00298760, D_L01_002550A0[G_levelId]);
            key = SIG_CalcCaseInsensitiveSignature__FPCc(Make__9ApeStringPCce(D_L01_00298BB8, g_main_LevelName[G_levelId], name));
            track = HasHash(&fasndLevelStreamSigTable, &key) ? GetHash(&fasndLevelStreamSigTable, &key) : -1;
            bank = D_L01_00326EE4;
            break;
        case 1:
            fileName = Make__9ApeStringPCce(D_L01_00298760, D_L01_002550A0[G_levelId]);
            key = SIG_CalcCaseInsensitiveSignature__FPCc(Make__9ApeStringPCce(D_L01_00298BB8, g_main_LevelName[G_levelId], name));
            track = HasHash(&fasndLevelStreamSigTable, &key) ? GetHash(&fasndLevelStreamSigTable, &key) : -1;
            bank = D_L01_00326EE0;
            break;
        case 2:
            fileName = Make__9ApeStringPCce(D_L01_00298740, D_L01_00255148[language]);
            key = SIG_CalcCaseInsensitiveSignature__FPCc(name);
            track = HasHash(&fasndVOSigTable, &key) ? GetHash(&fasndVOSigTable, &key) : -1;
            bank = D_L01_00326EE8;
            break;
        case 3:
            fileName = Make__9ApeStringPCce(D_L01_00298BC0, D_L01_00255148[language]);
            key = SIG_CalcCaseInsensitiveSignature__FPCc(name);
            track = HasHash(&fasndOperaSigTable, &key) ? GetHash(&fasndOperaSigTable, &key) : -1;
            bank = D_L01_00326EEC;
            break;
        case 4:
            fileName = Make__9ApeStringPCce(D_L01_00298BC0, D_L01_00255148[language]);
            key = SIG_CalcCaseInsensitiveSignature__FPCc(name);
            track = HasHash(&fasndOperaSigTable, &key) ? GetHash(&fasndOperaSigTable, &key) : -1;
            bank = D_L01_00326EF0;
            break;
        }
        if (track != 0xFFFFFFFF) {
            SNDSTREAM_StopInstance__FP19SoundStreamInstance(instance);
            MakeDeviceName__10ApePs2FilePCc(fileName);
            if (getSubSound__Q24FMOD5SoundiPPQ24FMOD5Sound(bank, track, &instance->sound) != 0) {
                return 0;
            }
            instance->active = 1;
            instance->type = type;
            instance->unk_08 = 0;
            instance->volume = volume;
            instance->unk_1C_5 = 0;
            instance->flag3 = 0;
            instance->unk_20 = 0;
            instance->unk_10 = 0;
            instance->unk_14 = 0;
            instance->unk_18 = 0;
            return instance;
        }
        Warn__6ApeLogPCce(D_L01_00298C40, name, type);
    }
    return 0;
}

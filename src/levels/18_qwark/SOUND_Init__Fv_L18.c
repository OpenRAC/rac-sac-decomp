/* SOUND_Init__Fv -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the sound engine: clears the sound tables, creates the channel groups,
 * opens the voice stream of the current language and the streams of the level, then
 * fills the maps that lead from a name hash to a stream track.
 */

typedef struct HashPair {
    unsigned int key;
    unsigned int value;
} HashPair;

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
typedef struct ChannelGroup ChannelGroup;
typedef struct Sound Sound;

typedef struct FMOD_CREATESOUNDEXINFO {
    int size;                               /* 0x00 */
    int w04, w08, w0C, w10, w14, w18;
    int firstTrack;                         /* 0x1C */
    int rest[19];
} FMOD_CREATESOUNDEXINFO;

extern System *SOUND_GetSystem__Fv(void);
extern void *memset(void *to, int value, unsigned int size);
extern int createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(System *system, const char *name, ChannelGroup **group);
extern int setVolume__Q24FMOD12ChannelGroupf(ChannelGroup *group, float volume);
extern int setStreamBufferSize__Q24FMOD6SystemUiUi(System *system, unsigned int size, unsigned int unit);
extern int createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(System *system, const char *name, unsigned int mode, FMOD_CREATESOUNDEXINFO *info, Sound **sound);
extern int GLOBALVARS_GetCurrentLanguage__Fv(void);
extern const char *Make__9ApeStringPCce(const char *fmt, ...);
extern const char *MakeDeviceName__10ApePs2FilePCc(const char *name);
extern void Add__t10ApeTBinMap2ZUiZUiRCUiUi(HashMap *map, const unsigned int *key, unsigned int value);
extern char D_L18_002C4ED0[0x700];
extern char D_L18_002C4EB8[8];
extern char D_L18_002C4EC0[8];
extern ChannelGroup *D_L18_002C55D0;
extern ChannelGroup *D_L18_002C55D4;
extern ChannelGroup *D_L18_002C55D8;
extern ChannelGroup *D_L18_002C55DC;
extern const char D_L18_0023BB70[];
extern const char D_L18_0023BB78[];
extern const char D_L18_0023BB80[];
extern const char D_L18_0023BB90[];
extern const float D_L18_001FDA18;
extern const char *const D_L18_001FDAA8[];
extern const char D_L18_0023BBC0[];
extern const char D_L18_0023BBE0[];
extern Sound *D_L18_002C55E8;
extern Sound *D_L18_002C55EC;
extern Sound *D_L18_002C55F0;
extern unsigned char D_L18_001FDA14;
extern unsigned char D_L18_001FDA15;
extern HashMap fasndVOSigTable;
extern HashMap fasndOperaSigTable;
extern HashMap fasndLevelStreamSigTable;
extern const HashPair D_L18_002401A8[402];
extern const HashPair D_L18_0023FE90[7];
extern const HashPair D_L18_0023FEC8[92];

void SOUND_Init__Fv(void)
{
    System *system = SOUND_GetSystem__Fv();
    FMOD_CREATESOUNDEXINFO info;
    const char *name;
    int language;
    unsigned int i;

    memset(D_L18_002C4ED0, 0, sizeof(D_L18_002C4ED0));
    memset(D_L18_002C4EB8, 0, sizeof(D_L18_002C4EB8));
    memset(D_L18_002C4EC0, 0, sizeof(D_L18_002C4EC0));
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L18_0023BB70, &D_L18_002C55D0);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L18_0023BB78, &D_L18_002C55D4);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L18_0023BB80, &D_L18_002C55D8);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L18_0023BB90, &D_L18_002C55DC);
    if (D_L18_002C55D4 != 0) {
        setVolume__Q24FMOD12ChannelGroupf(D_L18_002C55D4, D_L18_001FDA18);
    }
    setStreamBufferSize__Q24FMOD6SystemUiUi(system, 0x4000, 8);
    language = GLOBALVARS_GetCurrentLanguage__Fv();
    memset(&info, 0, sizeof(info));
    info.size = sizeof(info);
    info.firstTrack = 0;
    name = MakeDeviceName__10ApePs2FilePCc(Make__9ApeStringPCce(D_L18_0023BBC0, D_L18_001FDAA8[language]));
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x8010029, &info, &D_L18_002C55E8);
    name = MakeDeviceName__10ApePs2FilePCc(Make__9ApeStringPCce(D_L18_0023BBE0, D_L18_001FDAA8[language]));
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x801002A, &info, &D_L18_002C55EC);
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x8010029, &info, &D_L18_002C55F0);
    D_L18_001FDA14 = 1;
    for (i = 0; i < 402; i++) {
        unsigned int track = D_L18_002401A8[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndVOSigTable, &D_L18_002401A8[i].key, track);
    }
    for (i = 0; i < 7; i++) {
        unsigned int track = D_L18_0023FE90[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndOperaSigTable, &D_L18_0023FE90[i].key, track);
    }
    for (i = 0; i < 92; i++) {
        unsigned int track = D_L18_0023FEC8[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndLevelStreamSigTable, &D_L18_0023FEC8[i].key, track);
    }
    D_L18_001FDA15 = 0;
}

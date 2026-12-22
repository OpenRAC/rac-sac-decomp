/* SOUND_Init__Fv -- 688 bytes.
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

extern int G_levelId;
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
extern char D_L23_002BC050[0x700];
extern char D_L23_002BC038[8];
extern char D_L23_002BC040[8];
extern ChannelGroup *D_L23_002BC750;
extern ChannelGroup *D_L23_002BC754;
extern ChannelGroup *D_L23_002BC758;
extern ChannelGroup *D_L23_002BC75C;
extern const char D_L23_00233770[];
extern const char D_L23_00233778[];
extern const char D_L23_00233780[];
extern const char D_L23_00233790[];
extern const float D_L23_001F6198;
extern const char *const D_L23_001F6228[];
extern const char *const D_L23_001F61A0[];
extern const char D_L23_002337C0[];
extern const char D_L23_002337E0[];
extern Sound *D_L23_002BC768;
extern Sound *D_L23_002BC760;
extern Sound *D_L23_002BC764;
extern unsigned char D_L23_001F6194;
extern unsigned char D_L23_001F6195;
extern HashMap fasndVOSigTable;
extern HashMap fasndOperaSigTable;
extern HashMap fasndLevelStreamSigTable;
extern const HashPair D_L23_00237DA8[402];
extern const HashPair D_L23_00237A90[7];
extern const HashPair D_L23_00237AC8[92];

void SOUND_Init__Fv(void)
{
    System *system = SOUND_GetSystem__Fv();
    FMOD_CREATESOUNDEXINFO info;
    const char *name;
    int language;
    unsigned int i;

    memset(D_L23_002BC050, 0, sizeof(D_L23_002BC050));
    memset(D_L23_002BC038, 0, sizeof(D_L23_002BC038));
    memset(D_L23_002BC040, 0, sizeof(D_L23_002BC040));
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L23_00233770, &D_L23_002BC750);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L23_00233778, &D_L23_002BC754);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L23_00233780, &D_L23_002BC758);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L23_00233790, &D_L23_002BC75C);
    if (D_L23_002BC754 != 0) {
        setVolume__Q24FMOD12ChannelGroupf(D_L23_002BC754, D_L23_001F6198);
    }
    setStreamBufferSize__Q24FMOD6SystemUiUi(system, 0x9000, 8);
    language = GLOBALVARS_GetCurrentLanguage__Fv();
    memset(&info, 0, sizeof(info));
    info.size = sizeof(info);
    info.firstTrack = 0;
    name = MakeDeviceName__10ApePs2FilePCc(Make__9ApeStringPCce(D_L23_002337C0, D_L23_001F6228[language]));
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x8010029, &info, &D_L23_002BC768);
    name = MakeDeviceName__10ApePs2FilePCc(Make__9ApeStringPCce(D_L23_002337E0, D_L23_001F61A0[G_levelId]));
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x801002A, &info, &D_L23_002BC760);
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x801002A, &info, &D_L23_002BC764);
    D_L23_001F6194 = 1;
    for (i = 0; i < 402; i++) {
        unsigned int track = D_L23_00237DA8[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndVOSigTable, &D_L23_00237DA8[i].key, track);
    }
    for (i = 0; i < 7; i++) {
        unsigned int track = D_L23_00237A90[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndOperaSigTable, &D_L23_00237A90[i].key, track);
    }
    for (i = 0; i < 92; i++) {
        unsigned int track = D_L23_00237AC8[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndLevelStreamSigTable, &D_L23_00237AC8[i].key, track);
    }
    D_L23_001F6195 = 0;
}

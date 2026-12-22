/* SOUND_Init__Fv -- 576 bytes.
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
extern char D_FE_00141548[0x700];
extern char D_FE_00141530[8];
extern char D_FE_00141538[8];
extern ChannelGroup *D_FE_00141C48;
extern ChannelGroup *D_FE_00141C4C;
extern ChannelGroup *D_FE_00141C50;
extern ChannelGroup *D_FE_00141C54;
extern const char D_FE_00117310[];
extern const char D_FE_00117318[];
extern const char D_FE_00117320[];
extern const char D_FE_00117330[];
extern const float D_FE_000F4E20;
extern const char *const D_FE_000F4EB0[];
extern const char D_FE_00117360[];
extern Sound *D_FE_00141C60;
extern unsigned char D_FE_000F4E1C;
extern unsigned char D_FE_000F4E1D;
extern HashMap fasndVOSigTable;
extern HashMap fasndOperaSigTable;
extern HashMap fasndLevelStreamSigTable;
extern const HashPair D_FE_0011BA78[402];
extern const HashPair D_FE_0011B760[7];
extern const HashPair D_FE_0011B798[92];

void SOUND_Init__Fv(void)
{
    System *system = SOUND_GetSystem__Fv();
    FMOD_CREATESOUNDEXINFO info;
    const char *name;
    int language;
    unsigned int i;

    memset(D_FE_00141548, 0, sizeof(D_FE_00141548));
    memset(D_FE_00141530, 0, sizeof(D_FE_00141530));
    memset(D_FE_00141538, 0, sizeof(D_FE_00141538));
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_FE_00117310, &D_FE_00141C48);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_FE_00117318, &D_FE_00141C4C);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_FE_00117320, &D_FE_00141C50);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_FE_00117330, &D_FE_00141C54);
    if (D_FE_00141C4C != 0) {
        setVolume__Q24FMOD12ChannelGroupf(D_FE_00141C4C, D_FE_000F4E20);
    }
    setStreamBufferSize__Q24FMOD6SystemUiUi(system, 0x4000, 8);
    language = GLOBALVARS_GetCurrentLanguage__Fv();
    memset(&info, 0, sizeof(info));
    info.size = sizeof(info);
    info.firstTrack = 0;
    name = MakeDeviceName__10ApePs2FilePCc(Make__9ApeStringPCce(D_FE_00117360, D_FE_000F4EB0[language]));
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x8010029, &info, &D_FE_00141C60);
    D_FE_000F4E1C = 1;
    for (i = 0; i < 402; i++) {
        unsigned int track = D_FE_0011BA78[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndVOSigTable, &D_FE_0011BA78[i].key, track);
    }
    for (i = 0; i < 7; i++) {
        unsigned int track = D_FE_0011B760[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndOperaSigTable, &D_FE_0011B760[i].key, track);
    }
    for (i = 0; i < 92; i++) {
        unsigned int track = D_FE_0011B798[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndLevelStreamSigTable, &D_FE_0011B798[i].key, track);
    }
    D_FE_000F4E1D = 0;
}

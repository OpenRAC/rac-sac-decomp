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
extern char D_L01_003267D0[0x700];
extern char D_L01_003267B8[8];
extern char D_L01_003267C0[8];
extern ChannelGroup *D_L01_00326ED0;
extern ChannelGroup *D_L01_00326ED4;
extern ChannelGroup *D_L01_00326ED8;
extern ChannelGroup *D_L01_00326EDC;
extern const char D_L01_002986F0[];
extern const char D_L01_002986F8[];
extern const char D_L01_00298700[];
extern const char D_L01_00298710[];
extern const float D_L01_00255098;
extern const char *const D_L01_00255128[];
extern const char *const D_L01_002550A0[];
extern const char D_L01_00298740[];
extern const char D_L01_00298760[];
extern Sound *D_L01_00326EE8;
extern Sound *D_L01_00326EE0;
extern Sound *D_L01_00326EE4;
extern unsigned char D_L01_00255094;
extern unsigned char D_L01_00255095;
extern HashMap fasndVOSigTable;
extern HashMap fasndOperaSigTable;
extern HashMap fasndLevelStreamSigTable;
extern const HashPair D_L01_0029CD28[402];
extern const HashPair D_L01_0029CA10[7];
extern const HashPair D_L01_0029CA48[92];

void SOUND_Init__Fv(void)
{
    System *system = SOUND_GetSystem__Fv();
    FMOD_CREATESOUNDEXINFO info;
    const char *name;
    int language;
    unsigned int i;

    memset(D_L01_003267D0, 0, sizeof(D_L01_003267D0));
    memset(D_L01_003267B8, 0, sizeof(D_L01_003267B8));
    memset(D_L01_003267C0, 0, sizeof(D_L01_003267C0));
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L01_002986F0, &D_L01_00326ED0);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L01_002986F8, &D_L01_00326ED4);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L01_00298700, &D_L01_00326ED8);
    createChannelGroup__Q24FMOD6SystemPCcPPQ24FMOD12ChannelGroup(system, D_L01_00298710, &D_L01_00326EDC);
    if (D_L01_00326ED4 != 0) {
        setVolume__Q24FMOD12ChannelGroupf(D_L01_00326ED4, D_L01_00255098);
    }
    setStreamBufferSize__Q24FMOD6SystemUiUi(system, 0x4000, 8);
    language = GLOBALVARS_GetCurrentLanguage__Fv();
    memset(&info, 0, sizeof(info));
    info.size = sizeof(info);
    info.firstTrack = 0;
    name = MakeDeviceName__10ApePs2FilePCc(Make__9ApeStringPCce(D_L01_00298740, D_L01_00255128[language]));
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x8010029, &info, &D_L01_00326EE8);
    name = MakeDeviceName__10ApePs2FilePCc(Make__9ApeStringPCce(D_L01_00298760, D_L01_002550A0[G_levelId]));
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x801002A, &info, &D_L01_00326EE0);
    createStream__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, name, 0x801002A, &info, &D_L01_00326EE4);
    D_L01_00255094 = 1;
    for (i = 0; i < 402; i++) {
        unsigned int track = D_L01_0029CD28[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndVOSigTable, &D_L01_0029CD28[i].key, track);
    }
    for (i = 0; i < 7; i++) {
        unsigned int track = D_L01_0029CA10[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndOperaSigTable, &D_L01_0029CA10[i].key, track);
    }
    for (i = 0; i < 92; i++) {
        unsigned int track = D_L01_0029CA48[i].value;
        Add__t10ApeTBinMap2ZUiZUiRCUiUi(&fasndLevelStreamSigTable, &D_L01_0029CA48[i].key, track);
    }
    D_L01_00255095 = 0;
}

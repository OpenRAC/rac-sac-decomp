/* MEMCARDCLIENT_SetDisplayLanguage__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the translated display language in the memcard client while holding
 * its mutex, then returns 1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MEMCARDCLIENT_SetSupressMemcardOperation__Fb.c.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemcardClient {
    int mutex_id;            /* 0x00 */
    char pad_04[0x114];
    int display_language;    /* 0x118 */
} MemcardClient;

extern MemcardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern int PLATSYS_HIGSYS_TranslateLanguageCommonParam__FUi(unsigned int language);

int MEMCARDCLIENT_SetDisplayLanguage__FUi(unsigned int language)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, D_FE_00108AC8->mutex_id);
    D_FE_00108AC8->display_language = PLATSYS_HIGSYS_TranslateLanguageCommonParam__FUi(language);
    _$_12MutexTracker(&lock, 2);
    return 1;
}

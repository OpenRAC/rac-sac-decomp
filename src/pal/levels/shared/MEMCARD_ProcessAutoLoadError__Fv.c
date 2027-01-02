/* MEMCARD_ProcessAutoLoadError__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the result of the automatic load under the client mutex and returns
 * the text id of the matching error message.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemcardClient {
    int mutex;                  /* 0x000 */
    char pad_004[0xC8];
    unsigned int loadResult;    /* 0x0CC */
    char pad_0D0[0x40];
    int autoSaveSlot;           /* 0x110 */
} MemcardClient;

extern MemcardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

int MEMCARD_ProcessAutoLoadError__Fv(void)
{
    MutexTracker lock;
    int message;

    __12MutexTrackeri(&lock, D_FE_00108AC8->mutex);
    switch (D_FE_00108AC8->loadResult) {
    case 10:
        message = 0xB48;
        break;
    case 11:
        message = 0xB49;
        break;
    case 12:
        message = 0xB4A;
        break;
    case 13:
        message = 0xB4B;
        break;
    case 15:
        message = 0xB4D;
        break;
    default:
        message = 0xB4C;
        break;
    }
    _$_12MutexTracker(&lock, 2);
    return message;
}

/* MEMCARDCLIENT_SetUnicodeTextData__FPcN40 -- 952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the five unicode texts of a save into the buffers of the memory card client,
 * with its data locked. Fails when there is no client.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemCardClient {
    int mutex;                      /* 0x00 */
    char pad_04[0xF8];
    char *text[5];                  /* 0xFC */
} MemCardClient;

extern void *memcpy(void *dst, const void *src, unsigned int size);
extern MemCardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int inCharge);

int MEMCARDCLIENT_SetUnicodeTextData__FPcN40(char *text0, char *text1, char *text2, char *text3, char *text4)
{
    MutexTracker tracker;

    if (D_FE_00108AC8 == 0) {
        return 0;
    }
    __12MutexTrackeri(&tracker, D_FE_00108AC8->mutex);
    memcpy(D_FE_00108AC8->text[0], text0, 0x100);
    memcpy(D_FE_00108AC8->text[1], text1, 0x100);
    memcpy(D_FE_00108AC8->text[2], text2, 0x100);
    memcpy(D_FE_00108AC8->text[3], text3, 0x100);
    memcpy(D_FE_00108AC8->text[4], text4, 0x100);
    _$_12MutexTracker(&tracker, 2);
    return 1;
}

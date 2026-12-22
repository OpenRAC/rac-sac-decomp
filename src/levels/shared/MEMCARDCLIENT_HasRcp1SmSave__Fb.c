/* MEMCARDCLIENT_HasRcp1SmSave__Fb -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the memory card holds a save of the other game, while the client's data
 * is locked.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemCardClient {
    int mutex;                      /* 0x00 */
    char pad_04[0xBE];
    short foundSaves;               /* 0xC2 */
} MemCardClient;

extern MemCardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackerib(MutexTracker *self, int mutex, int wait);
extern void _$_12MutexTracker(MutexTracker *self, int inCharge);

int MEMCARDCLIENT_HasRcp1SmSave__Fb(int wait)
{
    MutexTracker lock;
    short saves;
    int found;

    __12MutexTrackerib(&lock, D_FE_00108AC8->mutex, wait);
    saves = D_FE_00108AC8->foundSaves;
    found = saves & 1;
    _$_12MutexTracker(&lock, 2);
    return found;
}

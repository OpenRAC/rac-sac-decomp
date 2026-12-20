/* MEMCARDCLIENT_GetSuppressMemcardOperationStuats__Fb -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the memory-card mutex around a read of the suppress-operation flag
 * in the memory-card client block and returns that flag.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

extern char *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackerib(MutexTracker *self, int mutex, int flag);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

int MEMCARDCLIENT_GetSuppressMemcardOperationStuats__Fb(int suppress)
{
    MutexTracker lock;
    unsigned char flag;

    __12MutexTrackerib(&lock, *(int *)D_FE_00108AC8, suppress);
    flag = D_FE_00108AC8[0x116];
    _$_12MutexTracker(&lock, 2);
    return flag;
}

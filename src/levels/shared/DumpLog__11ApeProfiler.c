/* DumpLog__11ApeProfiler -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the lines the profiler collected, under the heading of its current
 * mode, and clears the print request. The second function destroys the ram
 * cache of the file cache at exit.
 */

typedef struct LogLine {
    char text[0x110];
} LogLine;

typedef struct ApeArrayBase {
    char pad_00[0x14];
} ApeArrayBase;

typedef struct RamCache {
    ApeArrayBase entries;           /* 0x00 */
    ApeArrayBase names;             /* 0x14 */
} RamCache;

extern unsigned short _11ApeProfiler$s_numOutputLines;
extern int _11ApeProfiler$s_mode;
extern unsigned char _11ApeProfiler$s_PrintLog;
extern LogLine _11ApeProfiler$s_shadowOutput[];
/* The static cache of ApeFileCache::getInst. */
extern RamCache _Q212ApeFileCache25getInst__12ApeFileCache_0$s_ramCache
    __asm__("_Q212ApeFileCache25getInst__12ApeFileCache.0$s_ramCache");

extern int printf(const char *fmt, ...);
extern void Destroy__12ApeArrayBase(ApeArrayBase *self);

void DumpLog__11ApeProfiler(void)
{
    unsigned int i;

    if (_11ApeProfiler$s_numOutputLines == 0) {
        printf("Warning: profiler output is empty!\n");
        return;
    }

    if (_11ApeProfiler$s_mode == 1) {
        printf("  excl. | incl. |  #  | Name \n");
        printf("------------------------------\n");
    } else {
        printf("   incl.|  secs.  |  KB     |  Name \n");
        printf("------------------------------------\n");
    }

    for (i = 0; i < _11ApeProfiler$s_numOutputLines - 1; i++)
        printf(_11ApeProfiler$s_shadowOutput[i].text);

    if (_11ApeProfiler$s_mode == 0) {
        printf("------------------------------------\n");
        printf(_11ApeProfiler$s_shadowOutput[_11ApeProfiler$s_numOutputLines - 1].text);
    }
    _11ApeProfiler$s_PrintLog = 0;
}

/* Destroys the arrays of a cache, last one first. */
static __inline__ void DestroyRamCache(RamCache *self)
{
    Destroy__12ApeArrayBase(&self->names);
    Destroy__12ApeArrayBase(&self->entries);
}

/* Destroys the static ram cache at exit. */
void func_FE_0A1C00(void)
{
    DestroyRamCache(&_Q212ApeFileCache25getInst__12ApeFileCache_0$s_ramCache);
}

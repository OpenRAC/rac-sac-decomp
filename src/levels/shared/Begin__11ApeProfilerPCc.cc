/* Begin__11ApeProfilerPCc -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens an event of the profiler: it keeps the name, the event it is part of, its depth and the
 * time. As in the retail code, the cleared record of the children goes through a temporary on the
 * stack: its time is stored there and never read, and the padding behind its frame is copied
 * without being set.
 */

/* Reads the cycle counter of the processor. The assembler must not add a wait after it. */
static inline unsigned int EeCycles()
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tmfc0 %0,$9\n\t.set reorder" : "=r"(r));
    return r;
}

struct PlatformGlobals {
    int unk_000[0x10B];
    unsigned int time;          /* 0x42C */
    int unk_430[7];
    unsigned int frame;         /* 0x44C */
};

extern PlatformGlobals gplatformGlobals;

class ApeString {
public:
    static char *StrncpyTerm(char *to, const char *from, int size);
};

class ApeHash {
public:
    static unsigned int GenerateHash32(const char *text);
};

class ApeProfilerTick {
public:
    unsigned long time;         /* 0x00 */
    unsigned int frame;         /* 0x08 */

    ApeProfilerTick()
    {
        time = 0;
        frame = 0;
    }
    void Set();
};

struct ApeProfilerEvent {
    char name[0x40];            /* 0x00 */
    unsigned int id;            /* 0x40 */
    ApeProfilerTick start;      /* 0x48 */
    ApeProfilerTick elapsed;    /* 0x58 */
    ApeProfilerTick children;   /* 0x68 */
    unsigned int parent;        /* 0x78 */
    unsigned int depth;         /* 0x7C */
    unsigned char open;         /* 0x80 */
    float fraction;             /* 0x84 */
};

class ApeProfiler {
public:
    enum ETimeMode {
        TIME_CYCLES,
        TIME_PLATFORM
    };

    static const ETimeMode &GetTimeMode() { return s_timingMode; }

    static ApeProfilerEvent s_event[];
    static unsigned int s_lastOpenEvent;
    static unsigned int s_curEvent;
    static int s_currentlyOpen;
    static ETimeMode s_timingMode;
};

/* The time comes from the cycle counter of the processor or from the platform. */
inline void ApeProfilerTick::Set()
{
    if (ApeProfiler::GetTimeMode() == ApeProfiler::TIME_CYCLES) {
        time = EeCycles();
    } else {
        time = gplatformGlobals.time;
    }
    frame = gplatformGlobals.frame;
}

extern "C" void Begin__11ApeProfilerPCc(const char *name)
{
    ApeString::StrncpyTerm(ApeProfiler::s_event[ApeProfiler::s_curEvent].name, name, 0x40);
    ApeProfiler::s_event[ApeProfiler::s_curEvent].id = ApeHash::GenerateHash32(name);
    ApeProfiler::s_event[ApeProfiler::s_curEvent].depth = ApeProfiler::s_currentlyOpen++;
    ApeProfiler::s_event[ApeProfiler::s_curEvent].parent = ApeProfiler::s_lastOpenEvent;
    ApeProfiler::s_event[ApeProfiler::s_curEvent].fraction = 0.0f;
    ApeProfiler::s_event[ApeProfiler::s_curEvent].open = 1;
    ApeProfiler::s_event[ApeProfiler::s_curEvent].children = ApeProfilerTick();
    ApeProfiler::s_lastOpenEvent = ApeProfiler::s_curEvent;
    ApeProfiler::s_event[ApeProfiler::s_curEvent++].start.Set();
}

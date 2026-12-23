/* GetSystemTime__14MemCardManagerR2tm -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a calendar time from the clock of the console, converted to local time
 * and from packed decimal digits.
 */

typedef struct ClockTime {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} ClockTime;

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};

extern void *memset(void *dst, int value, unsigned int size);
extern int sceCdReadClock(ClockTime *clock);
extern void sceScfGetLocalTimefromRTC(ClockTime *clock);

static __inline__ int FromBcd(unsigned char value)
{
    return (value >> 4) * 10 + (value & 0xF);
}

void GetSystemTime__14MemCardManagerR2tm(struct tm *time)
{
    ClockTime clock;

    memset(time, 0, sizeof(*time));
    sceCdReadClock(&clock);
    sceScfGetLocalTimefromRTC(&clock);
    time->tm_year = FromBcd(clock.year) + 100;
    time->tm_mon = FromBcd(clock.month) - 1;
    time->tm_mday = FromBcd(clock.day);
    time->tm_hour = FromBcd(clock.hour);
    time->tm_min = FromBcd(clock.minute);
    time->tm_sec = FromBcd(clock.second);
    time->tm_isdst = 0;
}

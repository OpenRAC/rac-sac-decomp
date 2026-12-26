/* GetTimeDelta__13AglLoadScreen -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Seconds since the last frame of the loading screen, read from the cycle counter. While less
 * time than the frame length has gone by the answer is zero and the start stays where it is.
 */

/* Reads the cycle counter of the processor. The assembler must not add a wait after it. */
static __inline__ unsigned int EeCycles(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tmfc0 %0,$9\n\t.set reorder" : "=r"(r));
    return r;
}

typedef unsigned long long u64;

typedef struct AglLoadScreen {
    char pad_00[8];
    u64 start;                      /* 0x08 */
    float frameTime;                /* 0x10 */
} AglLoadScreen;

extern u64 _8ApeTimer$s_freq;
extern u64 GetMax__8ApeTimer(void);

static __inline__ u64 GetTicks(void)
{
    return EeCycles();
}

static __inline__ u64 Elapsed(u64 start, u64 now)
{
    if (start < now)
        return now - start;
    return now + (GetMax__8ApeTimer() - start);
}

static __inline__ float ToMilliseconds(u64 ticks)
{
    return (float)(unsigned int)(ticks * 1000000 / _8ApeTimer$s_freq) * 0.001f;
}

float GetTimeDelta__13AglLoadScreen(AglLoadScreen *self)
{
    u64 now = GetTicks();
    u64 start = self->start;
    float seconds = ToMilliseconds(Elapsed(start, now)) * 0.001f;

    if (seconds < self->frameTime)
        return 0.0f;
    self->start = now;
    return seconds;
}

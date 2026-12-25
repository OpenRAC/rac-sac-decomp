/* func_0015D0C0 -- 348 bytes.
 *
 * Closes one measurement of a clock that measures how much of the time is
 * used. The time since the last call and the time in use are added to smoothed
 * sums, where the percentage given is the weight of the old value, and the
 * share in percent is computed from them. Always returns 0.
 */

typedef struct TimeUse {
    unsigned int start;         /* 0x00 */
    unsigned int end;           /* 0x04 */
    char pad_08[0x8];
    unsigned int last;          /* 0x10 */
    unsigned int now;           /* 0x14 */
    float used;                 /* 0x18 */
    float total;                /* 0x1C */
    char pad_20[0x4];
    float percent;              /* 0x24 */
    char pad_28[0x4];
    unsigned int excluded;      /* 0x2C */
    int unk_30;                 /* 0x30 */
    int unk_34;                 /* 0x34 */
} TimeUse;

extern int func_00149DE0(unsigned int *time);

int func_0015D0C0(TimeUse *self, int weight)
{
    unsigned int now;
    float keep = (float)weight / 100.0f;
    float elapsed;
    float total;

    func_00149DE0(&now);
    self->end = now;
    self->now = now;
    if (self->now < self->last) {
        elapsed = 0.0f;
    } else {
        elapsed = (float)(self->now - self->last);
    }
    self->used *= keep;
    self->total = self->total * keep + elapsed;
    total = self->total * (1.0f - keep);
    if (self->end > self->start) {
        self->used += (float)(self->end - self->start - self->excluded) * 100.0f / total;
    }
    self->percent = self->used * (1.0f - keep);
    self->last = now;
    self->excluded = 0;
    self->unk_30 = 0;
    self->unk_34 = 0;
    return 0;
}

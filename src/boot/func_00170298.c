/* func_00170298 -- 280 bytes.
 *
 * A function of the boot executable at 0x00170298; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the position of a stream in the unit asked for: field 0x48 of
 * the attached object for 0x10100000, the kept position for 2, that position
 * divided by 1000 and multiplied by the rate for 1, and the source's answer
 * for other units. Unit 4 returns 0 without storing anything: the retail code
 * tests for unit 2 a second time in that branch, where it cannot hold, and so
 * does this. Returns 55 when the state at 0x10C is neither 0 nor 7, 37
 * without a place for the result, or the source's error.
 */

typedef struct Source Source;

typedef struct {
    char pad_00[0x48];
    int entry; /* 0x48 */
} Attached;

typedef struct {
    char pad_000[0x14];
    int format;           /* 0x014 */
    char pad_018[0x24];
    Source *source;       /* 0x03C */
    int channels;         /* 0x040 */
    int field_44;
    float rate;           /* 0x048 */
    char pad_04C[0xC0];
    int state;            /* 0x10C */
    char pad_110[0x34];
    Attached *attached;   /* 0x144 */
    int field_148;
    unsigned int current; /* 0x14C */
} Stream;

extern int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format);
extern int func_00163DB8(Source *source, unsigned int *position, int unit);

int func_00170298(Stream *self, unsigned int *position, int unit)
{
    int result;

    if (self->state != 0 && self->state != 7) {
        return 55;
    }
    if (!position) {
        return 37;
    }
    if (unit == 0x10100000) {
        *position = self->attached->entry;
    } else if (unit == 2) {
        *position = self->current;
    } else if (unit == 4 || unit == 1) {
        if (unit == 1) {
            *position = (unsigned int)(self->current / 1000.0f * self->rate);
        } else if (unit == 2) {
            func_00152170(self->current, position, self->channels, self->format);
        }
    } else {
        result = func_00163DB8(self->source, position, unit);
        if (result) {
            return result;
        }
    }
    return 0;
}

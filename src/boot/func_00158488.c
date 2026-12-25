/* func_00158488 -- 884 bytes.
 *
 * A function of the boot executable at 0x00158488; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks a block of settings and copies it into the system. The first word is
 * the block's size. Values out of range, and floats that are infinite, not a
 * number or denormal, give an error code. A field_2C below 0.0001 and a
 * field_38 out of range are replaced in the caller's block by the current ones.
 * The float check tells a number that is not one, minus infinity and plus
 * infinity apart, although all three give the same code.
 */

typedef struct Settings {
    int size;                   /* 0x00 */
    unsigned int field_04;      /* 0x04 */
    unsigned int field_08;      /* 0x08 */
    unsigned int field_0C;      /* 0x0C */
    int field_10;               /* 0x10 */
    unsigned int field_14;      /* 0x14 */
    char pad_18[0x0C];
    float field_24;             /* 0x24 */
    float field_28;             /* 0x28 */
    float field_2C;             /* 0x2C */
    float field_30;             /* 0x30 */
    unsigned int field_34;      /* 0x34 */
    unsigned int field_38;      /* 0x38 */
    char *name;                 /* 0x3C */
} Settings;

typedef struct System {
    char pad_000[0x81C];
    Settings settings;          /* 0x81C */
} System;

typedef union FloatBits {
    float value;
    unsigned int word;
} FloatBits;

extern int func_001532B0(const char *text);
extern void *func_00184704(void *dst, const void *src, unsigned int size);

static __inline__ int CheckFloat(float value)
{
    FloatBits u;
    long long bits;
    int sign;
    int exponent;
    long long fraction;

    u.value = value;
    bits = u.word;
    sign = bits >> 31;
    exponent = (bits & 0x7F800000) >> 23;
    fraction = bits & 0x7FFFFF;
    if (exponent == 255) {
        if (fraction != 0) {
            return 35;
        }
        if (sign == 1) {
            return 35;
        }
        if (sign == 0) {
            return 35;
        }
    }
    if (exponent == 0 && fraction != 0) {
        return 35;
    }
    return 0;
}

static __inline__ int IsLarger(int size, int limit)
{
    return size > limit;
}

int func_00158488(System *self, Settings *settings)
{
    int result;

    if (settings == 0) {
        return 37;
    }
    if (!IsLarger(settings->size, 12)) {
        return 37;
    }
    if (settings->field_08 > 65535 || settings->field_04 > 65535 || settings->field_0C > 65535) {
        return 37;
    }
    result = CheckFloat(settings->field_24);
    if (result != 0) {
        return result;
    }
    result = CheckFloat(settings->field_28);
    if (result != 0) {
        return result;
    }
    result = CheckFloat(settings->field_2C);
    if (result != 0) {
        return result;
    }
    result = CheckFloat(settings->field_30);
    if (result != 0) {
        return result;
    }
    if (settings->field_24 < 0.0f || settings->field_24 > 360.0f
        || settings->field_28 < settings->field_24 || settings->field_28 > 360.0f) {
        return 37;
    }
    if (settings->field_2C < 0.0001f) {
        settings->field_2C = self->settings.field_2C;
    } else if (settings->field_2C < 10.0f || settings->field_2C > 22050.0f) {
        return 37;
    }
    if (settings->field_30 < 0.0f || settings->field_34 > 65535 || settings->field_14 > 2) {
        return 37;
    }
    if (settings->name != 0 && func_001532B0(settings->name) >= 255) {
        return 37;
    }
    if (settings->field_38 == 0 || settings->field_38 > 30000) {
        settings->field_38 = self->settings.field_38;
    }
    func_00184704(&self->settings, settings, settings->size);
    return 0;
}

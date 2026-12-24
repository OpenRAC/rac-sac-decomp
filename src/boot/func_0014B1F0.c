/* func_0014B1F0 -- 600 bytes.
 *
 * A function of the boot executable at 0x0014B1F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears a block of settings and fills it from a block of levels
 * multiplied by the third argument. Five levels become integers through
 * func_0017B0B8, times 500 and rounded, or -10000 when the level is not
 * above 0; two others go through func_0017AF40. Only clears without both
 * blocks.
 */

typedef struct {
    int index;              /* 0x00 */
    int field_04;
    float field_08;
    float field_0C;
    int field_10;
    int field_14;
    int field_18;
    float field_1C;
    float field_20;
    float field_24;
    int field_28;
    float field_2C;
    float field_30[3];
    int field_3C;
    float field_40;
    float field_44[3];
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    int field_78;
} Settings;                 /* 0x7C */

typedef struct {
    int field_00;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
} Levels;

#define TO_INTEGER(level, scale) \
    ((level) > 0.0f ? (int)(func_0017B0B8(level) * 500.0f * (scale) + 0.5f) : -10000)

extern float func_0017AF40(float value);
extern float func_0017B0B8(float value);
extern void *func_001848AC(void *memory, int value, unsigned int size);

void func_0014B1F0(Settings *settings, const Levels *levels, float scale)
{
    func_001848AC(settings, 0, sizeof(Settings));
    if (!settings || !levels) return;
    settings->field_10 = TO_INTEGER(levels->field_04, scale);
    settings->field_14 = TO_INTEGER(levels->field_08, scale);
    settings->field_18 = TO_INTEGER(levels->field_0C, scale);
    settings->field_6C = levels->field_30 * scale;
    settings->field_1C = levels->field_10 * scale;
    settings->field_20 = levels->field_14 * scale;
    settings->field_28 = TO_INTEGER(levels->field_18, scale);
    settings->field_2C = levels->field_1C * scale;
    settings->field_3C = TO_INTEGER(levels->field_20, scale);
    settings->field_40 = levels->field_24 * scale;
    settings->field_70 = levels->field_34 * scale;
    settings->field_74 = levels->field_38 * scale;
    settings->field_64 = func_0017AF40(levels->field_28 * scale);
    settings->field_68 = func_0017AF40(levels->field_2C * scale);
}

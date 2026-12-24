/* func_0014B010 -- 480 bytes.
 *
 * A function of the boot executable at 0x0014B010; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the values of a block of settings, multiplied by the third
 * argument, to a block of running levels. Five integer values first go
 * through func_0017AF40, multiplied by 0.002, and two values go through
 * func_0017B0B8 when they are above 0. Does nothing without both blocks.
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

extern float func_0017AF40(float value);
extern float func_0017B0B8(float value);

void func_0014B010(Levels *levels, const Settings *settings, float scale)
{
    if (!levels || !settings) return;
    levels->field_04 += scale * func_0017AF40(settings->field_10 * 0.002f);
    levels->field_08 += scale * func_0017AF40(settings->field_14 * 0.002f);
    levels->field_0C += scale * func_0017AF40(settings->field_18 * 0.002f);
    levels->field_30 += scale * settings->field_6C;
    levels->field_10 += scale * settings->field_1C;
    levels->field_14 += scale * settings->field_20;
    levels->field_18 += scale * func_0017AF40(settings->field_28 * 0.002f);
    levels->field_1C += scale * settings->field_2C;
    levels->field_20 += scale * func_0017AF40(settings->field_3C * 0.002f);
    levels->field_24 += scale * settings->field_40;
    levels->field_34 += scale * settings->field_70;
    levels->field_38 += scale * settings->field_74;
    levels->field_28 += settings->field_64 > 0.0f ? scale * func_0017B0B8(settings->field_64) : 0.0f;
    levels->field_2C += settings->field_68 > 0.0f ? scale * func_0017B0B8(settings->field_68) : 0.0f;
}

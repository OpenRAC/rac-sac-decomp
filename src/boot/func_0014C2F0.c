/* func_0014C2F0 -- 100 bytes.
 *
 * A function of the boot executable at 0x0014C2F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the given amount, scaled by a function of 0.002 times the integer at
 * 0x10 of the second object, to the float at 0x04 of the first one.
 */

typedef struct {
    int field_00;
    float field_04;
} Target;

typedef struct {
    char pad_00[0x10];
    int field_10;
} Source;

extern float func_0017AF40(float x);

void func_0014C2F0(Target *target, const Source *source, float amount)
{
    if (target && source)
        target->field_04 += amount * func_0017AF40(source->field_10 * 0.002f);
}

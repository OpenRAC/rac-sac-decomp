/* GCSPAR_RefreshEnemyBoltConfig__FP22GCSPAR_EnemyBoltConfig -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the derived values of a particle setting record once: the time
 * from distance and speed, the ratio of the speed to its change, the
 * reciprocal of the speed, a step and a span from the step count (1 when
 * there are fewer than two steps) with their reciprocal and product, and for
 * red, green and blue the start value and the difference to the end colour as
 * floats.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_123E20.c.
 */

typedef struct {
    float distance_00;
    char pad_04[4];
    float end_speed_08;
    float speed_0C;
    char pad_10[8];
    int count_18;
    float length_1C;
    unsigned int start_colour_20;
    unsigned int end_colour_24;
    char pad_28[8];
    float time_30;
    float speed_ratio_34;
    float span_38;
    float per_span_3C;
    float step_40;
    float red_44;
    float red_range_48;
    float green_4C;
    float green_range_50;
    float blue_54;
    float blue_range_58;
    float per_speed_5C;
} Ramp;

extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);

static __inline__ float GetStep(int count)
{
    if (count < 2)
        return 1.0f;
    return 1.0f / (count - 1);
}

static __inline__ float GetSpan(int count, float length, float step, float per_speed)
{
    return count < 2 ? 1.0f : length * step * per_speed;
}

void GCSPAR_RefreshEnemyBoltConfig__FP22GCSPAR_EnemyBoltConfig(Ramp *ramp)
{
    int count;
    float length;
    float rate;
    float per_speed;
    float speed_ratio;
    float time;
    float step;
    float span;
    float per_span;
    int red;
    int green;
    int blue;
    int end_red;
    int end_green;
    int end_blue;

    MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    count = ramp->count_18;
    length = ramp->length_1C;
    rate = ramp->speed_0C / ramp->distance_00;
    per_speed = 1.0f / ramp->speed_0C;
    speed_ratio = ramp->speed_0C / (ramp->speed_0C - ramp->end_speed_08);
    time = 1.0f / rate;
    step = GetStep(count);
    span = GetSpan(count, length, step, per_speed);
    per_span = 1.0f / span;
    red = ramp->start_colour_20 & 0xFF;
    green = (ramp->start_colour_20 >> 8) & 0xFF;
    blue = (ramp->start_colour_20 >> 16) & 0xFF;
    end_red = ramp->end_colour_24 & 0xFF;
    end_green = (ramp->end_colour_24 >> 8) & 0xFF;
    end_blue = (ramp->end_colour_24 >> 16) & 0xFF;
    ramp->time_30 = time;
    ramp->speed_ratio_34 = speed_ratio;
    ramp->span_38 = span;
    ramp->step_40 = step * per_span;
    ramp->per_span_3C = per_span;
    ramp->red_44 = red;
    ramp->red_range_48 = red - end_red;
    ramp->green_4C = green;
    ramp->green_range_50 = green - end_green;
    ramp->blue_54 = blue;
    ramp->blue_range_58 = blue - end_blue;
    ramp->per_speed_5C = per_speed;
}

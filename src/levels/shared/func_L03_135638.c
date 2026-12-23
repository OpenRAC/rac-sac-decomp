/* func_L03_135638 -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the keyed frames before and after the current one, wrapping around on
 * a closed track, evaluates both key poses and blends them by the elapsed
 * time into the target pose. Then advances five damped springs towards that
 * target.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0574C8.c.
 */

typedef struct {
    char pad00[0xC];
    float *coef;
} Key;

typedef struct {
    char pad00[4];
    Key *keys;
    float *times;
    char pad0C[8];
    unsigned short count;
    unsigned char channels;
} Track;

typedef struct {
    char pad000[0xCFC];
    int cur;
    float time;
    char padD04[0x80];
    float from[5];
    float to[5];
    float velocity[5];
    float value[5];
} Pose;

extern float D_L03_002D8B90[5];
extern float D_L03_003DDDD8[5];
extern int GU_CurveIsClosed__FPC5Curvef(Track *track, float limit);
extern void func_L03_135598(float *dst, Pose *pose, float *coef, int count);

static __inline__ void Copy5(float *dst, float *src)
{
    int i;

    for (i = 0; i < 5; i++)
        dst[i] = src[i];
}

static __inline__ void StepSpring(float *value, float *velocity, float target, float gain, float damping)
{
    float error = *value - target;
    float v = (*velocity + error * gain) * damping;
    float next = v + error * damping;

    *value = next + target;
    *velocity = v - next * gain;
}

static __inline__ int IsKeyed(Key *keys, int index)
{
    keys += index;
    return keys->coef != 0;
}

void func_L03_135638(Pose *pose, Track *track)
{
    float from[5];
    float to[5];
    int wrap;
    int count;
    int cur;
    int stop;
    int next;
    int index;
    unsigned int i;
    int j;
    float before;
    float total;
    float blend;
    Key *keys;
    float *times;

    wrap = GU_CurveIsClosed__FPC5Curvef(track, 0.0625f);
    count = track->count;
    keys = track->keys;
    times = track->times;
    cur = pose->cur;
    stop = wrap ? cur - count : -1;
    before = pose->time;
    while (cur != stop) {
        index = cur > -1 ? cur : cur + count;
        if (IsKeyed(keys, index))
            break;
        before += times[index];
        cur--;
    }
    total = times[pose->cur] - pose->time;
    next = pose->cur + 1;
    stop = wrap ? next + count - 1 : count;
    for (; next != stop; next++) {
        int slot = next < count ? next : next - count;

        total += times[slot];
        if (IsKeyed(keys, slot))
            break;
    }
    if (cur == -1 || keys[cur].coef == 0) {
        Copy5(from, pose->from);
    } else {
        func_L03_135598(from, pose, keys[cur].coef, track->channels);
        Copy5(pose->from, from);
    }
    if (next == count || keys[next].coef == 0)
        Copy5(to, pose->from);
    else
        func_L03_135598(to, pose, keys[next].coef, track->channels);
    if (before + total < 1.0f / 1024.0f) {
        Copy5(pose->to, to);
    } else {
        blend = before / (before + total);
        for (j = 0; j < 5; j++)
            pose->to[j] = (to[j] - from[j]) * blend + from[j];
    }
    for (i = 0; i < 5; i++)
        StepSpring(&pose->value[i], &pose->velocity[i], pose->to[i], D_L03_002D8B90[i], D_L03_003DDDD8[i]);
}

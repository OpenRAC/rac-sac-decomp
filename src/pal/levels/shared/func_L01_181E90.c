/* func_L01_181E90 -- 560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the stick and button input, clamps it, and eases a yaw and a
 * pitch angle toward it, limiting the pitch.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0691B8.c.
 */

typedef struct {
    char pad_00[0x30];
    float sx_30;
    float sy_34;
} Globals;

typedef struct {
    char pad_00[0x94];
    unsigned int buttons_94;
    char pad_98[4];
    float ax_9C;
    float ay_A0;
    char pad_A4[0x3B4 - 0xA4];
    int enabled_3B4;
    char pad_3B8[0x6A8 - 0x3B8];
    float (*scaleFn_6A8)(void *);
    char pad_6AC[0x6C8 - 0x6AC];
    float yaw_6C8;
    float yawAng_6CC;
    char pad_6D0[8];
    float pitch_6D8;
    float pitchVel_6DC;
} Obj;

extern Globals *pGV;
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int b);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int b);
extern float func_L01_181E20(float, float, float, float, float);
extern float fabsf(float);

static inline float clampf(float v)
{
    float a = fabsf(v + 1.0f);
    float t = (v - 1.0f) + a;

    return ((t + 2.0f) - fabsf(2.0f - t)) * 0.25f;
}

void func_L01_181E90(Obj *o)
{
    unsigned int b;
    float x;
    float y;
    float k;
    float r;
    float n;

    b = o->buttons_94;
    x = o->ax_9C;
    y = o->ay_A0;
    if (CONTROLLER_GetWorldButtonLeft__FUi(b))
        x += 1.0f;
    if (CONTROLLER_GetWorldButtonRight__FUi(b))
        x -= 1.0f;
    if (b & 8)
        y -= 1.0f;
    if (b & 4)
        y += 1.0f;
    x = clampf(x * -pGV->sx_30);
    y = clampf(y * -pGV->sy_34);
    if (o->scaleFn_6A8 && o->enabled_3B4)
        k = o->scaleFn_6A8(o);
    else
        k = 1.0f;
    o->yawAng_6CC = func_L01_181E20(o->yawAng_6CC, -x, 45.0f * 3.1415927f / 180.0f * (1.0f / 25.0f),
                                  180.0f * 3.1415927f / 180.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 720.0f * 3.1415927f / 180.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
    o->yaw_6C8 = o->yaw_6C8 + k * o->yawAng_6CC;
    r = func_L01_181E20(o->pitchVel_6DC, y, 22.5f * 3.1415927f / 180.0f * (1.0f / 25.0f),
                      90.0f * 3.1415927f / 180.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 720.0f * 3.1415927f / 180.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
    n = o->pitch_6D8 + k * r;
    o->pitchVel_6DC = r;
    o->pitch_6D8 = n;
    if (n < -1.1344640254974365f) {
        o->pitch_6D8 = -1.1344640254974365f;
        o->pitchVel_6DC = 0.0f;
    } else if (n > 0.9599310755729675f) {
        o->pitch_6D8 = 0.9599310755729675f;
        o->pitchVel_6DC = 0.0f;
    }
}

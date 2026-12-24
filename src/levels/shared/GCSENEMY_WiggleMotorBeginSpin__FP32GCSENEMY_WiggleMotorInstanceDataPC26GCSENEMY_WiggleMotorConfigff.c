/* GCSENEMY_WiggleMotorBeginSpin__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfigff -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random time limit, rate and duration for the wiggle motor and rounds
 * the swing up to whole turns. The random number generator is called three
 * times, as in the game, but only the first result is read.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FD428.c.
 */

typedef struct {
    char pad_00[0x34];
    float rateMin_34;
    float rateMax_38;
    float durationMin_3C;
    float durationMax_40;
} WiggleConfig;

typedef struct {
    char pad_00[0x24];
    float limit_24;
    float f_28;
    float timePerRadian_2C;
    float phase_30;
} WiggleMotor;

extern int rand(void);
extern float ceilf(float x);

void GCSENEMY_WiggleMotorBeginSpin__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfigff(WiggleMotor *motor, WiggleConfig *config, float start, float end)
{
    float k = 4.656613e-10f;
    float rateMin = config->rateMin_34;
    float durationMin = config->durationMin_3C;
    float limitStep = (end - start) * k;
    float rateStep = (config->rateMax_38 - rateMin) * k;
    float durationStep = (config->durationMax_40 - durationMin) * k;
    float r = (float)rand();
    float duration;
    float rate;
    float limit;
    float phase;

    rand();
    rand();
    duration = durationMin + durationStep * r;
    rate = rateMin + rateStep * r;
    limit = start + limitStep * r;
    phase = ceilf(duration * rate * 0.15915494f) * 6.2831855f;

    motor->limit_24 = limit;
    motor->f_28 = 1.0f;
    motor->phase_30 = phase;
    motor->timePerRadian_2C = duration / phase;
}

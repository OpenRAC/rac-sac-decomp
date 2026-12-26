/* Update__22AglMaterialAnimChannelf -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an animated material value on by the given time. Counts the delay and the run time
 * down and changes between the two states; while it runs, the value goes up in a loop, back
 * and forth in a straight line between 0 and its end value, or along a sine curve between
 * minus and plus the end value.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct AglMaterialAnimChannel {
    float speed;                    /* 0x00 */
    float unk_04;                   /* 0x04 */
    float range;                    /* 0x08 */
    float minDelay;                 /* 0x0C */
    float maxDelay;                 /* 0x10 */
    float duration;                 /* 0x14 */
    float unk_18;                   /* 0x18 */
    float unk_1C;                   /* 0x1C */
    unsigned int smooth : 4;        /* 0x20 */
    unsigned int mode : 8;
    unsigned int state : 8;
    unsigned int unk_20_20 : 12;
    float value;                    /* 0x24 */
    float length;                   /* 0x28 */
    float time;                     /* 0x2C */
} AglMaterialAnimChannel;

extern void SetState__22AglMaterialAnimChannelQ222AglMaterialAnimChannel6EState(AglMaterialAnimChannel *self, int state);

/* The angle brought into the range from -pi to pi. */
static __inline__ float WrapAngle(float a)
{
    float half = -3.14159265f;
    float turns;

    if (a >= 0.0f) {
        half = 3.14159265f;
    }
    a += half;
    turns = a * 0.159154943f;
    turns = (int)turns;
    a -= turns * 6.28318531f;
    a -= half;
    return a;
}

static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float magnitude = EeAbs(a);
    float y = a * linear + a * square * magnitude;
    float smooth = 0.225f;

    return y + smooth * (y * EeAbs(y) - y);
}

static __inline__ int IsStopped(const AglMaterialAnimChannel *self)
{
    return self->mode == 3;
}

void Update__22AglMaterialAnimChannelf(AglMaterialAnimChannel *self, float dt)
{
    if (IsStopped(self)) {
        return;
    }
    switch (self->state) {
    case 0:
        self->length -= dt;
        if (self->length <= 0.0f) {
            SetState__22AglMaterialAnimChannelQ222AglMaterialAnimChannel6EState(self, 1);
        }
        break;
    case 1:
        if (self->duration > 0.0f) {
            self->length -= dt;
            if (self->length <= 0.0f) {
                dt += self->length;
                SetState__22AglMaterialAnimChannelQ222AglMaterialAnimChannel6EState(self, 0);
            }
        }
        switch (self->mode) {
        case 0:
            self->value += self->speed * dt;
            if (self->value < 0.0f) {
                self->value += self->range;
            }
            if (self->value >= self->range) {
                self->value -= self->range;
            }
            break;
        case 1:
            if (self->smooth & 1) {
                float period = self->range / self->speed;
                float phase;

                self->time += dt;
                if (self->time > period) {
                    self->time -= period;
                }
                phase = self->time / period;
                self->value = self->range * FastSin(WrapAngle(phase * 6.28318531f));
            } else {
                self->value += self->speed * dt;
                if (self->value < 0.0f) {
                    self->value = 0.0f;
                    self->speed = -self->speed;
                }
                if (self->value >= self->range) {
                    self->value = self->range - 9.99999975e-06f;
                    self->speed = -self->speed;
                }
            }
            break;
        }
        break;
    case 2:
        /* Nothing to do in this state; the retail code tests for it too. */
        break;
    }
}

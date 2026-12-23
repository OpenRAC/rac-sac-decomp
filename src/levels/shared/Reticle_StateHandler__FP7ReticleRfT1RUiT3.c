/* Reticle_StateHandler__FP7ReticleRfT1RUiT3 -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the blink and fade animation of a reticle and returns the size and
 * the two layer colours to draw it with.
 */

typedef struct ReticleParams {
    float innerSpin;            /* 0x00 */
    float outerSpin;            /* 0x04 */
    float height;               /* 0x08 */
    float width;                /* 0x0C */
    unsigned int innerColor;    /* 0x10 */
    unsigned int outerColor;    /* 0x14 */
    unsigned int innerLockColor; /* 0x18 */
    unsigned int outerLockColor; /* 0x1C */
} ReticleParams;

typedef struct Reticle {
    const ReticleParams *params; /* 0x00 */
    float innerAngle;           /* 0x04 */
    float outerAngle;           /* 0x08 */
    unsigned int state;         /* 0x0C */
    float timer;                /* 0x10 */
    int target;                 /* 0x14 */
    int targetType;             /* 0x18 */
    unsigned int innerMaterial; /* 0x1C */
    unsigned int outerMaterial; /* 0x20 */
    unsigned char locked;       /* 0x24 */
} Reticle;

typedef struct ReticleTarget {
    int unk_00;
    float scale;                /* 0x04 */
} ReticleTarget;

extern unsigned int COLOR_Lerp__FUiUif(unsigned int c0, unsigned int c1, float t);
extern ReticleTarget *func_L01_0491C8(int target);

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

void Reticle_StateHandler__FP7ReticleRfT1RUiT3(Reticle *self, float *width, float *height,
    unsigned int *innerColor, unsigned int *outerColor)
{
    switch (self->state) {
    case 1:
        self->timer += 0.1f;
        if (self->timer < 0.5f) {
            *width = Lerp(self->params->width, self->params->width * 1.5f, self->timer * 2.0f);
            *height = Lerp(self->params->height, self->params->height * 1.5f, self->timer * 2.0f);
        } else if (self->timer < 1.0f) {
            *width = Lerp(self->params->width * 1.5f, self->params->width, (self->timer - 0.5f) * 2.0f);
            *height = Lerp(self->params->height * 1.5f, self->params->height, (self->timer - 0.5f) * 2.0f);
        } else {
            self->state = 0;
            self->timer = 0.0f;
            *width = self->params->width;
            *height = self->params->height;
        }
        break;
    case 2:
        self->timer += 0.2f;
        *width = self->params->width;
        *height = self->params->height;
        if (self->timer < 0.5f) {
            *innerColor = COLOR_Lerp__FUiUif(self->params->innerColor, self->params->innerColor & 0xFFFFFF, self->timer * 2.0f);
            *outerColor = COLOR_Lerp__FUiUif(self->params->outerColor, self->params->outerColor & 0xFFFFFF, self->timer * 2.0f);
        } else if (self->timer < 1.0f) {
            *innerColor = COLOR_Lerp__FUiUif(self->params->innerColor & 0xFFFFFF, self->params->innerColor, (self->timer - 0.5f) * 2.0f);
            *outerColor = COLOR_Lerp__FUiUif(self->params->outerColor & 0xFFFFFF, self->params->outerColor, (self->timer - 0.5f) * 2.0f);
        } else {
            self->state = 0;
            self->timer = 0.0f;
            *innerColor = self->params->innerColor;
            *outerColor = self->params->outerColor;
        }
        break;
    case 0:
    case 3:
        *width = self->params->width;
        *height = self->params->height;
        break;
    }

    if (self->locked && self->targetType == 1) {
        ReticleTarget *target = func_L01_0491C8(self->target);

        if (target != 0) {
            *width *= target->scale;
            *height *= target->scale;
        }
    }

    if (self->state == 3) {
        *innerColor = 0x77CCCCCC;
        *outerColor = 0x77CCCCCC;
    } else if (self->locked) {
        *innerColor = self->params->innerLockColor;
        *outerColor = self->params->outerLockColor;
    } else if (self->state != 2) {
        *innerColor = self->params->innerColor;
        *outerColor = self->params->outerColor;
    }
}

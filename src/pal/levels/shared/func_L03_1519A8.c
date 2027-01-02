/* func_L03_1519A8 -- 2428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the dust cards of the suck cannon along the nodes of its air stream,
 * whirls them around the stream at its local width, and draws each one.
 */

typedef struct VEC3 {
    float x;                                    /* 0x00 */
    float y;                                    /* 0x04 */
    float z;                                    /* 0x08 */
} VEC3;

typedef struct SuckStreamParams {
    char pad_00[0x24];
    float speed;                                /* 0x24 */
} SuckStreamParams;

typedef struct SuckStreamNode {
    VEC3 position;                              /* 0x00 */
    char pad_0C[0xC];
    float width;                                /* 0x18 */
    float phase;                                /* 0x1C */
    char pad_20[4];
} SuckStreamNode;                               /* 0x24 */

typedef struct SuckStreamCard {
    float angle;                                /* 0x00 */
    float t;                                    /* 0x04 */
    unsigned int material;                      /* 0x08 */
    float size;                                 /* 0x0C */
    unsigned int color;                         /* 0x10 */
} SuckStreamCard;                               /* 0x14 */

typedef struct SuckStreamDust {
    unsigned int node;                          /* 0x00 */
    SuckStreamCard card;                        /* 0x04 */
} SuckStreamDust;                               /* 0x18 */

typedef struct SuckStream {
    char pad_000[0xC];
    SuckStreamParams *params;                   /* 0x00C */
    int timeLeft;                               /* 0x010 */
    unsigned char deferDraw;                    /* 0x014 */
    char pad_015[3];
    SuckStreamNode nodes[7];                    /* 0x018 */
    SuckStreamDust dust[20];                    /* 0x114 */
} SuckStream;

extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern float D_L03_003DBE38[];

extern float sqrtf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void func_L03_152328(SuckStreamDust *dust, SuckStreamParams *params, int anywhere, int atStart);
extern void DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *position, unsigned int material, float width,
                                                          float height, unsigned int color, float angle, int flags);
extern void DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *position, unsigned int material, float width,
                                                     float height, unsigned int color, float angle, int flags);

static __inline__ void Wrap(float *value, float low, float high)
{
    if (*value < low) {
        *value = high - (low - *value);
    } else if (*value > high) {
        *value = *value - high + low;
    }
}

static __inline__ void AtLeast(float *value, float low)
{
    if (*value < low) {
        *value = low;
    }
}

static __inline__ void LimitCard(SuckStreamCard *card, float smallest)
{
    AtLeast(&card->size, smallest);
    Wrap(&card->angle, -3.14159274f, 3.14159274f);
}

static __inline__ float Cubic(float a, float b, float c, float d, float t)
{
    float t2 = t * t;

    return a * t2 * t + b * t2 + c * t + d;
}

static __inline__ float NodeWidth(SuckStream *self, int i, float scale)
{
    float width = self->nodes[i].width * scale;
    float t = self->nodes[i].phase;

    if (t < 0.5f) {
        t = t + t;
    } else {
        t = 1.0f - (t - 0.5f) * 2.0f;
    }
    return width + width * Cubic(-2.0f, 3.0f, 0.0f, 0.0f, t) * 0.35f;
}

static __inline__ float Mix(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ unsigned char SafeNormalize(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);
    float length;
    float scale;

    if (lengthSquared < 9.53674316e-07f) {
        return 0;
    }
    length = sqrtf(lengthSquared);
    scale = 1.0f / length;
    Scale(v, v, scale);
    return 1;
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int AtMost(const unsigned int *value, unsigned int limit)
{
    return *Min(value, &limit);
}

static __inline__ unsigned char SafeCross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float lengthSquared;
    float length;
    float scale;

    Cross(out, a, b);
    lengthSquared = LengthSquared(out);
    if (lengthSquared < 9.53674316e-07f) {
        return 0;
    }
    length = sqrtf(lengthSquared);
    scale = 1.0f / length;
    out->x = scale * out->x;
    out->y = scale * out->y;
    out->z = scale * out->z;
    return 1;
}

static __inline__ void UnitCross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float length;
    float scale;

    Cross(out, a, b);
    length = sqrtf(LengthSquared(out));
    scale = 1.0f / length;
    out->x = scale * out->x;
    out->y = scale * out->y;
    out->z = scale * out->z;
}

void func_L03_1519A8(SuckStream *self, const VEC3 *nozzle)
{
    float speed = 0.2f;
    float scale;
    int i;

    if (self->params != 0) {
        speed = self->params->speed;
    }
    scale = 1.0f;
    if (self->params != 0 && self->timeLeft < 62) {
        scale = (float)self->timeLeft / 62.0f;
    }
    for (i = 0; i < 20; i++) {
        VEC3 position;
        VEC3 direction;
        VEC3 side;
        VEC3 offset;
        float width;
        unsigned int node;
        unsigned int alpha;

        self->dust[i].card.angle += -0.3f;
        self->dust[i].card.size -= 0.02f;
        LimitCard(&self->dust[i].card, 0.1f);

        if (self->dust[i].card.t >= 1.0f) {
            if (self->dust[i].node != 0) {
                self->dust[i].card.t -= 1.0f;
                self->dust[i].node--;
            } else {
                func_L03_152328(&self->dust[i], self->params, 0, 0);
            }
        } else if (self->dust[i].card.t < 0.0f) {
            if (self->dust[i].node < 6) {
                self->dust[i].card.t += 1.0f;
                self->dust[i].node++;
            } else {
                func_L03_152328(&self->dust[i], self->params, 0, 1);
            }
        }

        node = self->dust[i].node;
        width = NodeWidth(self, node, scale) * 1.2f;
        if (node != 0) {
            Lerp(&position, &self->nodes[node].position, &self->nodes[node - 1].position, self->dust[i].card.t);
            Subtract(&direction, &self->nodes[node].position, &self->nodes[node - 1].position);
            SafeNormalize(&direction);
            width = Mix(width, NodeWidth(self, node - 1, scale), self->dust[i].card.t);
            self->dust[i].card.t += speed * D_L03_003DBE38[node - 1];
        } else {
            position.x = (nozzle->x - self->nodes[0].position.x) * self->dust[i].card.t + self->nodes[0].position.x;
            position.y = (nozzle->y - self->nodes[0].position.y) * self->dust[i].card.t + self->nodes[0].position.y;
            position.z = (nozzle->z - self->nodes[0].position.z) * self->dust[i].card.t + self->nodes[0].position.z;
            Subtract(&direction, &self->nodes[node].position, nozzle);
            SafeNormalize(&direction);
            width = Mix(width, 0.06f, self->dust[i].card.t);
            self->dust[i].card.t += speed * (1.0f / 0.06f);
        }

        if (!SafeCross(&side, &direction, &G_UpVector)) {
            UnitCross(&side, &direction, &G_AtVector);
        }
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&offset, &side, &direction, self->dust[i].card.angle);
        AddScaled(&position, &position, &offset, width);

        if (self->deferDraw) {
            DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(&position, self->dust[i].card.material, self->dust[i].card.size,
                                                          self->dust[i].card.size, self->dust[i].card.color,
                                                          self->dust[i].card.angle, 0);
        } else {
            DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&position, self->dust[i].card.material, self->dust[i].card.size,
                                                     self->dust[i].card.size, self->dust[i].card.color,
                                                     self->dust[i].card.angle, 0);
        }

        alpha = self->dust[i].card.color >> 24;
        if (alpha < 0x55) {
            unsigned int faded = alpha + 0x25;

            self->dust[i].card.color = (self->dust[i].card.color & 0xFFFFFF) | (AtMost(&faded, 0xFF) << 24);
        }
    }
}

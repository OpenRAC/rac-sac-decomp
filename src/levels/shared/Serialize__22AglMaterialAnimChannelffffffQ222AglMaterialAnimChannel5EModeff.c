/* Serialize__22AglMaterialAnimChannelffffffQ222AglMaterialAnimChannel5EModeff -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up one animated value of a material from its description: the speed, the number of steps, the
 * range, the times of the wave, the centre and the mode. A value with no speed gets the mode that never
 * changes and nothing else. A value that swings back and forth without steps becomes a smooth one.
 */

typedef struct AVec2 {
    float x, y;
} AVec2;

typedef struct AglMaterialAnimChannel {
    float speed;                    /* 0x00 */
    float steps;                    /* 0x04 */
    float range;                    /* 0x08 */
    float minDelay;                 /* 0x0C */
    float maxDelay;                 /* 0x10 */
    float duration;                 /* 0x14 */
    AVec2 center;                   /* 0x18 */
    unsigned int smooth : 4;        /* 0x20 */
    unsigned int mode : 8;          /* 1 back and forth, 3 never changes */
    unsigned int state : 8;
    unsigned int unk_20_20 : 12;
    float value;                    /* 0x24 */
    float length;                   /* 0x28 */
    float time;                     /* 0x2C */
} AglMaterialAnimChannel;

static __inline__ void AVec2_Set(AVec2 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

void Serialize__22AglMaterialAnimChannelffffffQ222AglMaterialAnimChannel5EModeff(AglMaterialAnimChannel *self,
    float speed, float steps, float range, float minDelay, float maxDelay, float duration, unsigned int mode,
    float centerX, float centerY)
{
    if (speed == 0.0f) {
        self->mode = 3;
        return;
    }
    self->speed = speed;
    self->steps = steps;
    self->range = range;
    AVec2_Set(&self->center, centerX, centerY);
    self->minDelay = minDelay;
    self->maxDelay = maxDelay;
    self->duration = duration;
    self->mode = mode;
    if (self->mode == 1 && self->steps == 0.0f) {
        self->smooth = 1;
    }
}

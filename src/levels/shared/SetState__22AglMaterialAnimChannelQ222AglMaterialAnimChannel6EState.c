/* SetState__22AglMaterialAnimChannelQ222AglMaterialAnimChannel6EState -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts an animation channel in a new state, picks the time that the state
 * lasts and starts its clock again.
 */

typedef struct ApeRandom ApeRandom;

typedef struct AglMaterialAnimChannel {
    char pad_00[0xC];
    float minDelay;                 /* 0x0C */
    float maxDelay;                 /* 0x10 */
    float duration;                 /* 0x14 */
    char pad_18[8];
    unsigned int field_20 : 12;     /* 0x20 */
    unsigned int state : 8;
    unsigned int field_22 : 12;
    char pad_24[4];
    float length;                   /* 0x28 */
    float time;                     /* 0x2C */
} AglMaterialAnimChannel;

extern ApeRandom g_apeRandom;
extern float GetFloat32__9ApeRandomff(ApeRandom *self, float lo, float hi);

void SetState__22AglMaterialAnimChannelQ222AglMaterialAnimChannel6EState(AglMaterialAnimChannel *self, int state)
{
    switch (state) {
    case 0:
        self->length = GetFloat32__9ApeRandomff(&g_apeRandom, self->minDelay, self->maxDelay);
        self->state = 0;
        break;
    case 1:
        self->length = self->duration;
        self->state = 1;
        break;
    case 2:
        self->state = 2;
        break;
    }
    self->time = 0.0f;
}

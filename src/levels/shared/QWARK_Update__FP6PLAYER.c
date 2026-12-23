/* QWARK_Update__FP6PLAYER -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of Qwark: hides the bolt counter, sets his height easing,
 * runs his states and keeps the camera at his distance and height.
 */

typedef struct EasedValue {
    char pad_00[0xC];
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0x1D4];
    EasedValue easedHeight;         /* 0x1D4 */
    char pad_1EC[0x78];
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x4F4];
    float targetOffsetY;            /* 0x75C */
} PLAYER;

extern void HUD_HideBoltCounter__FUi(unsigned int player);
extern void QWARK_StateUpdate__FP6PLAYER(PLAYER *self);
extern void QWARK_PostUpdate__FP6PLAYER(PLAYER *self);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);

static __inline__ void SetEase(EasedValue *value, float a, float b, float c)
{
    value->unk_0C = a;
    value->unk_10 = b;
    value->unk_14 = c;
}

void QWARK_Update__FP6PLAYER(PLAYER *self)
{
    HUD_HideBoltCounter__FUi(3);
    SetEase(&self->easedHeight, 0.3f, 0.2f, 10000.0f);
    self->abilities |= 0x1000;
    QWARK_StateUpdate__FP6PLAYER(self);
    QWARK_PostUpdate__FP6PLAYER(self);
    self->targetOffsetY = 2.2f;
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(11.0f, 0, 1.0f, 2);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(3.8f, 0, 1.0f, 2);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(1.0f, 0, 1.0f, 2);
}

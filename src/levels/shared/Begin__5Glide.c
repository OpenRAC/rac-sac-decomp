/* Begin__5Glide -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts Clank's glide: plays its animation, clears the data of the state and
 * eases the camera to a view from above.
 */

typedef struct Moby Moby;

typedef struct CLANK {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x158];
    int anim;                   /* 0x3BC */
    char pad_3C0[0xD4C];
    float lookUp;               /* 0x110C */
    float lookUpSpeed;          /* 0x1110 */
    unsigned char lookUpEasing; /* 0x1114 */
} CLANK;

typedef struct GlideData {
    float field_00;             /* 0x00 */
    float field_04;             /* 0x04 */
    float field_08;             /* 0x08 */
    float field_0C;             /* 0x0C */
    float field_10;             /* 0x10 */
    float field_14;             /* 0x14 */
} GlideData;

typedef struct StateContext {
    char pad_00[0xC];
    GlideData *data;            /* 0x0C */
    CLANK *clank;               /* 0x10 */
} StateContext;

typedef struct Glide {
    int unk_00;
    StateContext *context;      /* 0x04 */
} Glide;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Begin__5Glide(Glide *self)
{
    CLANK *clank = self->context->clank;
    GlideData *data;

    clank->anim = 11;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(clank->moby, 11, 0.2f, 0, 1, 0.0f);
    data = self->context->data;
    data->field_00 = 0.0f;
    data->field_04 = 0.0f;
    data->field_08 = 0.0f;
    data->field_0C = 0.0f;
    data->field_10 = 0.0f;
    data->field_14 = 0.0f;
    clank->lookUp = -0.2f;
    clank->lookUpSpeed = 0.0f;
    clank->lookUpEasing = 1;
}

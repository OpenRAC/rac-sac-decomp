/* ButtonWallMounted_SetFormPushLocation__FP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the place, relative to the button, from which it is pushed; it depends
 * on the model of the current form.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x20];
    unsigned int name; /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct {
    int pushed;        /* 0x00 */
    VEC4 pushLocation; /* 0x04 */
} ButtonState;

typedef struct {
    char pad_00[0x40];
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    ButtonState *state; /* 0x58 */
} Moby;

extern VEC4 D_L29_002BF148;

static __inline__ void Set(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ButtonWallMounted_SetFormPushLocation__FP4Moby(Moby *self)
{
    ButtonState *state = self->state;

    switch (self->type->forms[self->form].name) {
    case 0x2AF10CC3:
        Set(&state->pushLocation, -0.35f, -0.5f, 0.9f);
        break;
    case 0xF1CDA184:
        Set(&state->pushLocation, -0.15f, 0.0f, 0.7f);
        break;
    case 0x7398F148:
    case 0xA7F84242:
        Set(&state->pushLocation, -0.15f, 0.2f, 0.7f);
        break;
    case 0x2117B6C5:
    case 0xCC894CA4:
    default:
        Copy(&state->pushLocation, &D_L29_002BF148);
        break;
    }
    state->pushLocation.w = 1.0f;
}

/* RoboRatchet_UseGadgebotCamera__FP4Moby -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the suit state runs, points the camera at the target gadgebot, or at the
 * middle of all the active ones, and sets the camera distance and height.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    struct RoboRatchetState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys; /* 0x3C */
} MobyType;

typedef struct SuitWaitData {
    Moby *gadgebot; /* 0x00 */
} SuitWaitData;

typedef struct State {
    char pad_00[0x4];
    struct StateMachine *machine; /* 0x04 */
} State;

typedef struct StateMachine {
    State *first; /* 0x00 */
    State *current; /* 0x04 */
    State *previous; /* 0x08 */
    SuitWaitData *data; /* 0x0C */
} StateMachine;

typedef struct RoboRatchetState {
    char pad_00[0x8];
    State suitWait; /* 0x08 */
    char pad_10[0x34];
    StateMachine machine; /* 0x44 */
} RoboRatchetState;

extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_DisableCenterControl__Fv(void);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float weight, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float weight, int blend);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

int RoboRatchet_UseGadgebotCamera__FP4Moby(Moby *self)
{
    RoboRatchetState *state = self->state;
    State *current = state->machine.current;
    Moby *gadgebot;

    if (current != &state->suitWait) {
        return 0;
    }
    gadgebot = current->machine->data->gadgebot;
    if (gadgebot == 0) {
        return 0;
    }
    if (gadgebot->mode == 1) {
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&gadgebot->pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
    } else {
        int count = 0;
        MobyType *type = MOBY_GetType__FUi(0xFFE9696F);
        VEC3 center = { 0.0f, 0.0f, 0.0f };
        unsigned int i;

        for (i = 0; i < type->numMobys; i++) {
            Moby *moby = &type->mobys[i];

            if ((moby->flags & 7) == 1) {
                Add(&center, &center, &moby->pos);
                count++;
            }
        }
        if (count > 0) {
            Scale(&center, &center, 1.0f / count);
            CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&center, 1.0f, -CAMERA_GetFov__Fv(), 0);
        }
    }
    CAMDRIVER_SetTargetJoyInputs__Fff(0.0f, 0.0f);
    CAMDRIVER_DisableCenterControl__Fv();
    CAMDRIVER_EnableControl__Fb(0);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(6.0f, 10, 1.0f, 2);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(2.0f, 10, 1.0f, 2);
    return 1;
}

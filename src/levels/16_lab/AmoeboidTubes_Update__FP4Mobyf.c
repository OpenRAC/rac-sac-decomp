/* AmoeboidTubes_Update__FP4Mobyf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the liquid of a tube upwards and starts it again below the tube once it
 * has passed the top, which depends on the model of the tube.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    struct TubesState *state;               /* 0x58 */
} Moby;

typedef struct TubesState {
    char pad_00[8];
    Moby *liquid;                           /* 0x08 */
    char pad_0C[4];
    float speed;                            /* 0x10 */
} TubesState;

void AmoeboidTubes_Update__FP4Mobyf(Moby *self, float dt)
{
    TubesState *state = self->state;
    float height = 8.0f;

    if (self->type->forms[self->form].id == 0xBD40D23F) {
        height = 4.0f;
    }
    state->liquid->pos.y += state->speed;
    if (state->liquid->pos.y >= self->pos.y + height) {
        state->liquid->pos.y = self->pos.y - 0.5f;
    }
}

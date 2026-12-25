/* GetWheelPos__9GBP_WheelP4VEC3 -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the bot's place beside the wheel: outwards by the offset's x and
 * raised by its y. The height is written twice, the second time without the
 * outward part.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct WheelData {
    char pad_00[0x18];
    VEC3 offset;                /* 0x18 */
    Moby *wheel;                /* 0x24 */
} WheelData;

typedef struct StateMachine {
    char pad_00[0xC];
    WheelData *data;            /* 0x0C */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern void GadgetBotWheel_GetOutDir__FP4MobyP4VEC3(Moby *wheel, VEC3 *out);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

void GetWheelPos__9GBP_WheelP4VEC3(State *self, VEC3 *out)
{
    WheelData *data = self->machine->data;
    Moby *wheel = data->wheel;
    VEC3 dir;

    GadgetBotWheel_GetOutDir__FP4MobyP4VEC3(wheel, &dir);
    AddScaled(out, &wheel->pos, &dir, data->offset.x);
    out->y = wheel->pos.y + data->offset.y;
}

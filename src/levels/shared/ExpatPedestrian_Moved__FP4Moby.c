/* ExpatPedestrian_Moved__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the height of the pedestrian the first time it moves, then holds it
 * there while the height lock is on.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    char pad_00[0x75];
    unsigned char lockHeight; /* 0x75 */
    char pad_76[0x1A];
    unsigned char hasHeight;  /* 0x90 */
    float height;             /* 0x94 */
} PedestrianState;

void ExpatPedestrian_Moved__FP4Moby(Moby *self)
{
    PedestrianState *state = (PedestrianState *)self->state;

    if (state->lockHeight) {
        if (!state->hasHeight) {
            state->hasHeight = 1;
            state->height = self->pos.z;
        } else {
            self->pos.z = state->height;
        }
    }
}

/* Lvl04GondolaWallPusher_DidPush__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the wall push at most once per frame and tells whether it moved the player.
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
    unsigned int frame;       /* 0x00 */
    unsigned char didPush;    /* 0x04 */
} WallPusherState;

extern unsigned int g_frameCount;
extern void Lvl04GondolaWallPusher_Push__FP4Moby(Moby *self);

unsigned char Lvl04GondolaWallPusher_DidPush__FP4Moby(Moby *self)
{
    WallPusherState *state = (WallPusherState *)self->state;

    if (state->frame != g_frameCount) {
        Lvl04GondolaWallPusher_Push__FP4Moby(self);
        state->frame = g_frameCount;
    }
    return state->didPush;
}

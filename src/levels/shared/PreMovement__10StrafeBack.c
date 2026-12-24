/* PreMovement__10StrafeBack -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Saves the player's facing spring, lets the travel spring drive the facing
 * during the movement step, and remembers the starting position.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SPRING_V4 {
    VEC4 pos;                   /* 0x00 */
    VEC4 target;                /* 0x10 */
    VEC4 velocity;              /* 0x20 */
    float params[3];            /* 0x30 */
} SPRING_V4;

typedef struct StrafeBackData {
    VEC4 startPos;              /* 0x00 */
    SPRING_V4 forward;          /* 0x10 */
} StrafeBackData;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0xBC - 0x40];
    SPRING_V4 travel;           /* 0xBC */
    SPRING_V4 forward;          /* 0xF8 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    StrafeBackData *data;       /* 0x0C */
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct StrafeBack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} StrafeBack;

extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PreMovement__10StrafeBack(StrafeBack *self)
{
    PLAYER *player = self->machine->player;
    StrafeBackData *data = self->machine->data;
    SPRING_V4 *forward = &player->forward;
    SPRING_V4 *travel = &player->travel;

    GU_CopySpring_V4__FP9SPRING_V4T0b(&data->forward, forward, 0);
    GU_CopySpring_V4__FP9SPRING_V4T0b(forward, travel, 0);
    Copy(&data->startPos, &player->pos);
}

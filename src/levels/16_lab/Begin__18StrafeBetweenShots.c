/* Begin__18StrafeBetweenShots -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the strafe side from the side of the camera the enemy is on, then
 * swaps it at random with the configured probability.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
} Moby;

typedef struct StrafeBetweenShotsData {
    unsigned char strafeRight;  /* 0x00 */
} StrafeBetweenShotsData;

typedef struct StateMachine {
    char pad_00[0xC];
    StrafeBetweenShotsData *data; /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct StrafeConfig {
    char pad_00[0x68];
    float swapChance;           /* 0x68 */
} StrafeConfig;

typedef struct StrafeController {
    char pad_00[0x3C];
    StrafeConfig *config;       /* 0x3C */
} StrafeController;

typedef struct StrafeBetweenShots {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x0C - 0x08];
    StrafeController *controller; /* 0x0C */
} StrafeBetweenShots;

extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern int rand(void);

void Begin__18StrafeBetweenShots(StrafeBetweenShots *self)
{
    Moby *moby = self->machine->moby;
    StrafeBetweenShotsData *data = self->machine->data;
    StrafeConfig *config = self->controller->config;
    MATRIX4 *camera = CAMDRIVER_GetWorldMatrix__Fv();
    VEC2 offset;

    offset.x = moby->matrix.pos.x - camera->pos.x;
    offset.y = moby->matrix.pos.z - camera->pos.z;
    data->strafeRight = offset.x * camera->right.x + offset.y * camera->right.z < 0.0f;
    if (rand() * (1.0f / 2147483648.0f) <= config->swapChance) {
        data->strafeRight ^= 1;
    }
}

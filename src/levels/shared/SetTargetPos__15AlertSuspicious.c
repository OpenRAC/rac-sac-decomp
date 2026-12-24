/* SetTargetPos__15AlertSuspicious -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the enemy to a random point around the place that made it suspicious.
 *
 * As in the original code, the whole vector is cleared first, although x and z are
 * overwritten before they are read.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct Navigate Navigate;

typedef struct AlertData {
    char pad_00[8];
    float x; /* 0x08 */
    float z; /* 0x0C */
} AlertData;

typedef struct AlertConfig {
    char pad_00[0x18];
    float searchRadius; /* 0x18 */
} AlertConfig;

typedef struct AlertInfo {
    AlertData *data;     /* 0x00 */
    AlertConfig *config; /* 0x04 */
} AlertInfo;

typedef struct AlertSuspicious {
    char pad_00[0x10];
    AlertInfo *alert;   /* 0x10 */
    Navigate *navigate; /* 0x14 */
} AlertSuspicious;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

static __inline__ float RandFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * RandFloat();
}

static __inline__ void AddAlertPos(VEC3 *pos, const AlertData *data)
{
    pos->x += data->x;
    pos->z += data->z;
}

void SetTargetPos__15AlertSuspicious(AlertSuspicious *self)
{
    VEC3 pos = { 0.0f, 0.0f, 0.0f };
    float angle = RandFloat() * 2.0f * 3.14159274f;
    float radius;

    pos.x = cosf(angle);
    pos.z = sinf(angle);
    radius = RandRange(0.75f, self->alert->config->searchRadius);
    pos.x *= radius;
    pos.z *= radius;
    AddAlertPos(&pos, self->alert->data);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
}

/* Create__12SkierContentP4MobyPC4VEC3T2 -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a skier at a point with a given up direction, turned towards the
 * player's vehicle, and starts the sound it keeps.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    VEC3 left;                  /* 0x00 */
    float leftW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 at;                    /* 0x20 */
    float atW;
    VEC3 pos;                   /* 0x30 */
    float posW;
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    struct SkierContent *content;   /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

typedef struct Vehicle {
    VEC3 up;                    /* 0x00 */
    char pad_0C[0x84];
} Vehicle;

typedef struct SkierContent {
    Vehicle vehicle;            /* 0x000 */
    char pad_90[4];
    int unk_94;                 /* 0x094 */
    float unk_98;               /* 0x098 */
    float unk_9C;               /* 0x09C */
    char pad_A0[0x124];
    unsigned int sound;         /* 0x1C4 */
} SkierContent;

/* The vehicle the player rides. */
typedef struct PlayerVehicle {
    Moby *moby;                 /* 0x00 */
} PlayerVehicle;

extern PlayerVehicle g_cvPMoby;
extern const SOUND_ASSET_HANDLE D_L08_00321BF0;
extern void Vehicle_Init__FP7Vehicle(Vehicle *vehicle);
extern void VehicleEnemy_Create__FP4Moby(Moby *moby);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Create__12SkierContentP4MobyPC4VEC3T2(void *self, Moby *moby, const VEC3 *pos, const VEC3 *up)
{
    SkierContent *content = moby->content;
    VEC3 look;

    Vehicle_Init__FP7Vehicle(&content->vehicle);
    content->unk_94 = 0;
    content->unk_98 = 0.0f;
    moby->drawFlags = 4;
    moby->mode = 0;
    CopyVec(&moby->pos, pos);
    CopyVec(&content->vehicle.up, up);
    Subtract(&look, &g_cvPMoby.moby->pos, &moby->pos);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->left, &moby->at, &content->vehicle.up, &look);
    CopyVec(&moby->up, &content->vehicle.up);
    moby->leftW = 0.0f;
    moby->upW = 0.0f;
    moby->atW = 0.0f;
    moby->posW = 1.0f;
    content->unk_9C = 0.0f;
    VehicleEnemy_Create__FP4Moby(moby);
    content->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L08_00321BF0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

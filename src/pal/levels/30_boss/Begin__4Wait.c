/* Begin__4Wait -- 88 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the wait behaviour: clears its transient data and picks a random
 * duration of 50 to 61 updates.
 */

typedef struct WaitData {
    int elapsed;                    /* 0x00 */
    int duration;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
} WaitData;

typedef struct BehaviorOwner {
    char pad_00[0xC];
    WaitData *data;                 /* 0x0C */
} BehaviorOwner;

typedef struct Wait {
    char pad_00[4];
    BehaviorOwner *owner;           /* 0x04 */
} Wait;

extern int rand(void);

/* Returns a random integer from low up to, but not including, low + range. */
static __inline__ int RandomRange(int low, int range)
{
    return low + rand() % range;
}

void Begin__4Wait(Wait *self)
{
    WaitData *data = self->owner->data;

    data->duration = RandomRange(50, 12);
    data->elapsed = 0;
    data->field_08 = 0;
    data->field_0C = 0;
}

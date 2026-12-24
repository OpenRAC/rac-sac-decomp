/* __12MutexTrackerib -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a tracker that holds no mutex yet and creates its mutex if asked to.
 */

typedef struct MutexTracker {
    int mutex;              /* 0x00 */
    unsigned char locked;   /* 0x04 */
} MutexTracker;

extern void InitMutex__12MutexTrackeri(MutexTracker *self, int count);

MutexTracker *__12MutexTrackerib(MutexTracker *self, int count, int create)
{
    self->locked = 0;
    if (create)
        InitMutex__12MutexTrackeri(self, count);
    return self;
}

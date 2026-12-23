/* __12MutexTrackeri -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a tracker that holds no mutex yet and creates its mutex.
 */

typedef struct MutexTracker {
    int mutex;              /* 0x00 */
    unsigned char locked;   /* 0x04 */
} MutexTracker;

void InitMutex__12MutexTrackeri(MutexTracker *self, int count);

MutexTracker *__12MutexTrackeri(MutexTracker *self, int count)
{
    self->locked = 0;
    InitMutex__12MutexTrackeri(self, count);
    return self;
}

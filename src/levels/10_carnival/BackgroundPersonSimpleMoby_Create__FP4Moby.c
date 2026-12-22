/* BackgroundPersonSimpleMoby_Create__FP4Moby -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the simple background persons of a moby, one at every point of its list. The
 * point names one of the six kinds of person.
 */

typedef struct PersonPoint {
    float x;
    float y;
    float z;
    float *data;
} PersonPoint;

typedef struct PersonList {
    int pad0;
    PersonPoint *points;
    char pad8[0xC];
    unsigned short count;
} PersonList;

typedef struct PersonKind {
    unsigned int form;
    float height;
    float radius;
} PersonKind;

typedef struct PersonParams {
    PersonList *list;
    int pad4[2];
    PersonKind kinds[6];
} PersonParams;

typedef struct Moby {
    char pad0[0x45];
    unsigned char state;
    unsigned char group;
    char pad47[0xD];
    PersonParams *params;
} Moby;

extern void BackgroundPersonSimple_Create__FPC4VEC3fUiffi(const PersonPoint *position, float angle, unsigned int form, float height, float radius, int group);

void BackgroundPersonSimpleMoby_Create__FP4Moby(Moby *moby)
{
    PersonParams *params = moby->params;
    PersonList *list = params->list;
    int i;

    for (i = 0; i < list->count; i++) {
        PersonPoint *point = &list->points[i];
        float *data = point->data;
        float angle = data[0];

        switch ((int)data[1]) {
        case 1:
            BackgroundPersonSimple_Create__FPC4VEC3fUiffi(point, angle, params->kinds[0].form, params->kinds[0].height, params->kinds[0].radius, moby->group);
            break;
        case 2:
            BackgroundPersonSimple_Create__FPC4VEC3fUiffi(point, angle, params->kinds[1].form, params->kinds[1].height, params->kinds[1].radius, moby->group);
            break;
        case 3:
            BackgroundPersonSimple_Create__FPC4VEC3fUiffi(point, angle, params->kinds[2].form, params->kinds[2].height, params->kinds[2].radius, moby->group);
            break;
        case 4:
            BackgroundPersonSimple_Create__FPC4VEC3fUiffi(point, angle, params->kinds[3].form, params->kinds[3].height, params->kinds[3].radius, moby->group);
            break;
        case 5:
            BackgroundPersonSimple_Create__FPC4VEC3fUiffi(point, angle, params->kinds[4].form, params->kinds[4].height, params->kinds[4].radius, moby->group);
            break;
        case 6:
            BackgroundPersonSimple_Create__FPC4VEC3fUiffi(point, angle, params->kinds[5].form, params->kinds[5].height, params->kinds[5].radius, moby->group);
            break;
        }
    }
    moby->state = 1;
}

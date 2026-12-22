/* BackgroundPersonMoby_Create__FP4Moby -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the background persons of a moby, one at every point of its list. The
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
    unsigned short form;
    unsigned short head;
    float height;
    float radius;
    unsigned int flags;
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

extern void BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(const PersonPoint *position, float angle, unsigned int form, unsigned int head, float height, float radius, int group, unsigned int flags);

void BackgroundPersonMoby_Create__FP4Moby(Moby *moby)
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
            BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(point, angle, params->kinds[0].form, params->kinds[0].head, params->kinds[0].height, params->kinds[0].radius, moby->group, params->kinds[0].flags);
            break;
        case 2:
            BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(point, angle, params->kinds[1].form, params->kinds[1].head, params->kinds[1].height, params->kinds[1].radius, moby->group, params->kinds[1].flags);
            break;
        case 3:
            BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(point, angle, params->kinds[2].form, params->kinds[2].head, params->kinds[2].height, params->kinds[2].radius, moby->group, params->kinds[2].flags);
            break;
        case 4:
            BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(point, angle, params->kinds[3].form, params->kinds[3].head, params->kinds[3].height, params->kinds[3].radius, moby->group, params->kinds[3].flags);
            break;
        case 5:
            BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(point, angle, params->kinds[4].form, params->kinds[4].head, params->kinds[4].height, params->kinds[4].radius, moby->group, params->kinds[4].flags);
            break;
        case 6:
            BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(point, angle, params->kinds[5].form, params->kinds[5].head, params->kinds[5].height, params->kinds[5].radius, moby->group, params->kinds[5].flags);
            break;
        }
    }
    moby->state = 1;
}

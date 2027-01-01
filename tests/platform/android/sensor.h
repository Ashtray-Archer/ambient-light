#include <sys/types.h>
typedef int ASensorManager;
typedef int ASensor;
typedef int ASensorEventQueue;
typedef struct { int type; int64_t timestamp; float data[16]; } ASensorEvent;
#define ASENSOR_TYPE_LIGHT 5
ASensorManager *ASensorManager_getInstanceForPackage(const char *);
const ASensor *ASensorManager_getDefaultSensor(ASensorManager *, int);
ASensorEventQueue *ASensorManager_createEventQueue(ASensorManager *, void *, int, void *, void *);
int ASensorManager_destroyEventQueue(ASensorManager *, ASensorEventQueue *);
int ASensor_getMinDelay(const ASensor *);
int ASensorEventQueue_enableSensor(ASensorEventQueue *, const ASensor *);
int ASensorEventQueue_disableSensor(ASensorEventQueue *, const ASensor *);
int ASensorEventQueue_setEventRate(ASensorEventQueue *, const ASensor *, int);
ssize_t ASensorEventQueue_getEvents(ASensorEventQueue *, ASensorEvent *, size_t);

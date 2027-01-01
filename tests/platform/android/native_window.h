#include <stdint.h>
typedef struct { int width, height, stride; void *bits; } ANativeWindow_Buffer;
#define WINDOW_FORMAT_RGBA_8888 1
int ANativeWindow_setBuffersGeometry(void *, int, int, int);
int ANativeWindow_lock(void *, ANativeWindow_Buffer *, void *);
int ANativeWindow_unlockAndPost(void *);

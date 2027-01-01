/* Run the exact pinned light loop with simulated lifecycle, event queue and
 * buffer posts. No renderer, sampling or state logic is copied here. */
#define _POSIX_C_SOURCE 200809L
#define INSTRUMENT_KIND 3
#include <assert.h>
#include "instrument/native_main.c"

static int sensor, queue, manager;
static bool present, pending;
static int step, frames;
static ASensorEvent sample;
static struct android_app app;
static uint32_t pixels[400][320];
ASensorManager *ASensorManager_getInstanceForPackage(const char *package)
{
    assert(!strcmp(package, "com.isomorphisms.ambientlight"));
    return &manager;
}
const ASensor *ASensorManager_getDefaultSensor(ASensorManager *m, int type)
{
    assert(m == &manager && type == 5);
    return present ? &sensor : NULL;
}
ASensorEventQueue *ASensorManager_createEventQueue(ASensorManager *m, void *l, int id, void *f, void *d)
{
    assert(m && l && id == 3 && !f && !d);
    return &queue;
}
int ASensorManager_destroyEventQueue(ASensorManager *m, ASensorEventQueue *q)
{ assert(m && q); return 0; }
int ASensor_getMinDelay(const ASensor *s) { assert(s); return 0; }
int ASensorEventQueue_enableSensor(ASensorEventQueue *q, const ASensor *s)
{ assert(q && s); return 0; }
int ASensorEventQueue_disableSensor(ASensorEventQueue *q, const ASensor *s)
{ assert(q && s); return 0; }
int ASensorEventQueue_setEventRate(ASensorEventQueue *q, const ASensor *s, int rate)
{ assert(q && s && rate > 0); return 0; }
ssize_t ASensorEventQueue_getEvents(ASensorEventQueue *q, ASensorEvent *event, size_t count)
{
    assert(q && count == 1);
    if (!pending) return 0;
    *event = sample;
    pending = false;
    return 1;
}
int ANativeWindow_setBuffersGeometry(void *w, int x, int y, int format)
{ assert(w && !x && !y && format == 1); return 0; }
int ANativeWindow_lock(void *w, ANativeWindow_Buffer *buffer, void *area)
{
    assert(w && !area);
    *buffer = (ANativeWindow_Buffer){320,400,320,pixels};
    return 0;
}
static int ink(int top, int rows)
{
    int count = 0;
    for (int y = top; y < top + rows; ++y)
        for (int x = 0; x < 320; ++x)
            if (pixels[y][x] != 0xff161616U) ++count;
    return count;
}
int ANativeWindow_unlockAndPost(void *w)
{
    assert(w);
    struct instrument *state = app.userData;
    const char *labels[] = {"WAITING", "ANDROID READING", "INVALID READING", "ANDROID READING", "WAITING"};
    assert(frames < 5);
    assert(!strcmp(state->status, present ? labels[frames] : "NO SENSOR"));
    bool valid = present && (frames == 1 || frames == 3);
    assert(state->have_sample == valid && ink(80,14) > 0);
    assert((ink(150,28) > 0) == valid && (ink(350,14) > 0) == valid);
    if (valid) assert(state->value[0] == (frames == 1 ? 0.0F : 17.0F));
    if (valid && frames == 1) {
        uint8_t zero[560];
        assert(sf57_render_coverage('0',4,0,0,zero,sizeof(zero)));
        for (int i = 0; i < 560; ++i)
            assert((pixels[150 + i / 20][150 + i % 20] != 0xff161616U) == (zero[i] != 0));
    }
    ++frames;
    return 0;
}
int __android_log_print(int level, const char *tag, const char *message, ...)
{ assert(level && tag && message); return 0; }
int ALooper_pollOnce(int timeout, int *fd, int *events, void **source)
{
    assert(timeout == -1 && !fd && !events);
    *source = NULL;
    if (step == 0) {
        ++step;
        app.onAppCmd(&app, APP_CMD_GAINED_FOCUS);
        return 0;
    }
    if (present && step <= 3) {
        sample = (ASensorEvent){5,step,{step == 1 ? 0.0F : step == 2 ? -1.0F : 17.0F}};
        pending = true;
        ++step;
        return 3;
    }
    if (present) {
        app.onAppCmd(&app, APP_CMD_LOST_FOCUS);
        pending = true;
        app.onAppCmd(&app, APP_CMD_GAINED_FOCUS);
        assert(!pending);
    }
    app.destroyRequested = 1;
    return 0;
}
int main(void)
{
    for (int trial = 0; trial < 2; ++trial) {
        app = (struct android_app){.window=pixels, .looper=&queue};
        present = trial == 0;
        frames = step = 0;
        android_main(&app);
        assert(frames == (present ? 5 : 1));
    }
    puts("PASS zero lux glyph, negative input, next valid sample, stale resume and absent hardware");
    return 0;
}

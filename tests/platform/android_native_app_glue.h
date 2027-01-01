enum { APP_CMD_INIT_WINDOW = 1, APP_CMD_GAINED_FOCUS, APP_CMD_LOST_FOCUS,
       APP_CMD_TERM_WINDOW, ALOOPER_POLL_ERROR = -4 };
struct android_app {
    void *userData, *window, *looper;
    int destroyRequested;
    void (*onAppCmd)(struct android_app *, int);
};
struct android_poll_source {
    void (*process)(struct android_app *, struct android_poll_source *);
};
int ALooper_pollOnce(int, int *, int *, void **);

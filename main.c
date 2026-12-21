#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int h;
    int m;
    int node;
    int disk;
    int free;
} Event;

int readEvent(Event *event);

int main(void) {
    return 0;
}

int readEvent(Event *event) {
    return scanf("%d:%d %d %d %d",
                 &event->h,
                 &event->m,
                 &event->node,
                 &event->disk,
                 &event->free) == 5;
}

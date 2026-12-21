#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 100
#define ARCHIVE_LIMIT 96

typedef struct {
    int h;
    int m;
    int node;
    int disk;
    int free;
} Event;

int readEvent(Event *event);
int isDuplicate(Event events[], int count, Event *newEvent);
int shouldArchive(int count, int minutesPassed);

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

int isDuplicate(Event events[], int count, Event *newEvent) {
    for (int i = 0; i < count; i++) {
        if (events[i].node == newEvent->node &&
            events[i].disk == newEvent->disk &&
            events[i].free == newEvent->free) {
            return 1;
        }
    }

    return 0;
}

int shouldArchive(int count, int minutesPassed) {
    if (count >= ARCHIVE_LIMIT || minutesPassed >= 60) {
        return 1;
    }

    return 0;
}

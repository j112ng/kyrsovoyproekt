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
int writeArchive(Event events[], int count);
int processBuffer(Event events[], int *count, int minutesPassed);
int updateAbsoluteTime(int h, int m);

int main(void) {
    Event buffer[BUFFER_SIZE];
    Event *seen = malloc(100 * sizeof(Event));
int seenCount = 0;
int seenCapacity = 100;

if (seen == NULL) {
    printf("Ошибка выделения памяти\n");
    return 1;
}
    Event event;

    int count = 0;
    int received = 0;
    int duplicates = 0;
    int archived = 0;

    int previousTime = -1;
    int dayOffset = 0;
    int archiveStart = -1;

    while (readEvent(&event)) {
        received++;

        int currentTime = updateAbsoluteTime(event.h, event.m);

        if (previousTime != -1 && currentTime < previousTime) {
            dayOffset += 1440;
        }

        currentTime += dayOffset;
        previousTime = currentTime;

        if (count > 0) {
            int oldCount = count;

            if (processBuffer(buffer, &count,
                              currentTime - archiveStart)) {
                archived += oldCount;
                archiveStart = currentTime;
            }
        }

        if (isDuplicate(seen, seenCount, &event)) {
    duplicates++;
    continue;
}

if (seenCount >= seenCapacity) {
    seenCapacity *= 2;

    Event *temp = realloc(seen, seenCapacity * sizeof(Event));

    if (temp == NULL) {
        printf("Ошибка выделения памяти\n");
        free(seen);
        return 1;
    }

    seen = temp;
}

seen[seenCount++] = event;
        

        if (count == 0) {
            archiveStart = currentTime;
        }

        buffer[count++] = event;

        if (count >= ARCHIVE_LIMIT) {
            int oldCount = count;

            if (processBuffer(buffer, &count, 0)) {
                archived += oldCount;
                archiveStart = currentTime;
            }
        }
    }

    if (count > 0) {
        if (writeArchive(buffer, count)) {
            archived += count;
        }
    }

    printf("Получено сообщений: %d\n", received);
    printf("Отброшено дубликатов: %d\n", duplicates);
    printf("Записано в архив: %d\n", archived);
    
    free(seen);
    return 0;
}

int readEvent(Event *event) {
    return scanf("%d:%d %d %d %d",
                 &event->h, &event->m,
                 &event->node, &event->disk, &event->free) == 5;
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
    return count >= ARCHIVE_LIMIT || minutesPassed >= 60;
}

int writeArchive(Event events[], int count) {
    FILE *file = fopen("archive.txt", "a");

    if (file == NULL) {
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%02d:%02d %d %d %d\n",
                events[i].h, events[i].m,
                events[i].node, events[i].disk, events[i].free);
    }

    fclose(file);
    return 1;
}

int processBuffer(Event events[], int *count, int minutesPassed) {
    if (!shouldArchive(*count, minutesPassed)) {
        return 0;
    }

    if (writeArchive(events, *count)) {
        *count = 0;
        return 1;
    }

    return 0;
}

int updateAbsoluteTime(int h, int m) {
    return h * 60 + m;
}

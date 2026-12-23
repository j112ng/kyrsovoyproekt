#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define BUFFER_SIZE 100
#define ARCHIVE_LIMIT 96

typedef struct {
    int h;
    int m;
    int node;
    int disk;
    int free;
} Event;

int readEvent(Event* event);
int isDuplicate(Event events[], int count, Event* newEvent);
int shouldArchive(int count, int minutesPassed);
int writeArchive(Event events[], int count);
int processBuffer(Event events[], int* count,
    int minutesPassed, int* duplicates);
int updateAbsoluteTime(int h, int m);

int main(void) {
    setlocale(LC_ALL, "RUS");
    
    Event buffer[BUFFER_SIZE];

    Event event;

    int count = 0;
    int received = 0;
    int duplicates = 0;
    int archived = 0;

    int previousTime = -1;
    int dayOffset = 0;
    int archiveStart = -1;
    Event* seen = malloc(BUFFER_SIZE * sizeof(Event));
    int seenCount = 0;
    int seenCapacity = BUFFER_SIZE;

    if (seen == NULL) {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    while (readEvent(&event)) {
        received++;

        int currentTime = updateAbsoluteTime(event.h, event.m);

        if (previousTime != -1 && currentTime < previousTime) {
            dayOffset += 1440;
        }

        previousTime = currentTime;
        currentTime += dayOffset;

        if (count > 0) {
            int written = processBuffer(buffer, &count,
                currentTime - archiveStart,
                &duplicates);

            if (written > 0) {
                archived += written;
                archiveStart = currentTime;
            }
        }


        if (isDuplicate(seen, seenCount, &event)) {
            duplicates++;
            continue;
        }

        if (seenCount >= seenCapacity) {
            seenCapacity *= 2;

            Event* temp = realloc(seen,
                seenCapacity * sizeof(Event));

            if (temp == NULL) {
                printf("Ошибка выделения памяти.\n");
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
            int written = processBuffer(buffer, &count, 0, &duplicates);

            if (written > 0) {
                archived += written;
                archiveStart = currentTime;
            }
        }
    }

    if (count > 0) {
        int written = processBuffer(buffer, &count, 60, &duplicates);
        archived += written;
    }

    printf("Получено сообщений: %d\n", received);
    printf("Отброшено дубликатов: %d\n", duplicates);
    printf("Записано в архив: %d\n", archived);

    free(seen);
    return 0;
}

int readEvent(Event* event) {
    return scanf("%d:%d %d %d %d",
        &event->h, &event->m,
        &event->node, &event->disk, &event->free) == 5;
}

int isDuplicate(Event events[], int count, Event* newEvent) {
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
    FILE* file = fopen("archive.txt", "a");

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

int processBuffer(Event events[], int* count,
    int minutesPassed, int* duplicates) {

    if (!shouldArchive(*count, minutesPassed)) {
        return 0;
    }

    int uniqueCount = 0;

    for (int i = 0; i < *count; i++) {
        if (isDuplicate(events, uniqueCount, &events[i])) {
            (*duplicates)++;
        }
        else {
            events[uniqueCount] = events[i];
            uniqueCount++;
        }
    }

    if (writeArchive(events, uniqueCount)) {
        *count = 0;
        return uniqueCount;
    }

    return 0;
}



int updateAbsoluteTime(int h, int m) {
    return h * 60 + m;
}

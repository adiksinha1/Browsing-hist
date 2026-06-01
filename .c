#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Webpage {
    char url[200];
    time_t timestamp;
    struct Webpage* prev;
    struct Webpage* next;
    int visitCount;
};

struct Webpage* history = NULL;

// Create new webpage node
struct Webpage* createWebpage(char url[]) {
    struct Webpage* newPage = (struct Webpage*)malloc(sizeof(struct Webpage));
    strcpy(newPage->url, url);
    newPage->timestamp = time(NULL);
    newPage->prev = NULL;
    newPage->next = NULL;
    newPage->visitCount = 1;
    return newPage;
}

// Add webpage
void addWebpage(char url[]) {
    struct Webpage* current = history;

    while (current != NULL) {
        if (strcmp(current->url, url) == 0) {
            current->visitCount++;
            current->timestamp = time(NULL);
            return;
        }
        current = current->next;
    }

    struct Webpage* newPage = createWebpage(url);
    newPage->next = history;

    if (history != NULL) {
        history->prev = newPage;
    }

    history = newPage;
}

// Display history
void displayHistory() {
    struct Webpage* current = history;
    char buffer[100];

    while (current != NULL) {
        strftime(buffer, sizeof(buffer), "%a, %d %b %Y %H:%M:%S",
                 localtime(&current->timestamp));

        printf("URL: %s, Timestamp: %s\n", current->url, buffer);
        current = current->next;
    }
}

// Delete webpage
void deleteWebpage(char url[]) {
    struct Webpage* current = history;

    while (current != NULL) {
        if (strcmp(current->url, url) == 0) {
            if (current->prev != NULL)
                current->prev->next = current->next;
            else
                history = current->next;

            if (current->next != NULL)
                current->next->prev = current->prev;

            free(current);
            printf("Deleted: %s\n", url);
            return;
        }
        current = current->next;
    }

    printf("URL not found in history.\n");
}

// Clear history
void clearHistory() {
    struct Webpage* current = history;

    while (current != NULL) {
        struct Webpage* temp = current;
        current = current->next;
        free(temp);
    }

    history = NULL;
    printf("History cleared.\n");
}

// Get visit count
int getVisitCount(char url[]) {
    struct Webpage* current = history;

    while (current != NULL) {
        if (strcmp(current->url, url) == 0)
            return current->visitCount;
        current = current->next;
    }

    return 0;
}

// Count nodes
int getSize() {
    int size = 0;
    struct Webpage* current = history;

    while (current != NULL) {
        size++;
        current = current->next;
    }

    return size;
}

// Convert linked list to array
void toArray(struct Webpage* arr[]) {
    struct Webpage* current = history;
    int i = 0;

    while (current != NULL) {
        arr[i++] = current;
        current = current->next;
    }
}

// Swap
void swap(struct Webpage** a, struct Webpage** b) {
    struct Webpage* temp = *a;
    *a = *b;
    *b = temp;
}

// Partition for quicksort
int partition(struct Webpage* arr[], int low, int high) {
    int pivot = arr[high]->visitCount;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j]->visitCount >= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Quicksort
void quickSort(struct Webpage* arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Display most visited
void displayMostVisited() {
    int size = getSize();

    if (size == 0) {
        printf("No browsing history.\n");
        return;
    }

    struct Webpage* arr[size];
    toArray(arr);

    quickSort(arr, 0, size - 1);

    printf("Most Visited Websites (Descending Order):\n");
    for (int i = 0; i < size; i++) {
        printf("URL: %s (Visits: %d)\n",
               arr[i]->url,
               arr[i]->visitCount);
    }
}

// Main
int main() {
    int choice;
    char input[200];

    while (1) {
        printf("\n1. Enter URL to add to history\n");
        printf("2. Display browsing history\n");
        printf("3. Delete URL from history\n");
        printf("4. Clear history\n");
        printf("5. Check visit count for URL\n");
        printf("6. Display most visited websites\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Enter URL: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';
                addWebpage(input);
                break;

            case 2:
                printf("Browsing History:\n");
                displayHistory();
                break;

            case 3:
                printf("Enter URL to delete: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';
                deleteWebpage(input);
                break;

            case 4:
                clearHistory();
                break;

            case 5:
                printf("Enter URL: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';
                printf("Visit count for %s: %d\n",
                       input,
                       getVisitCount(input));
                break;

            case 6:
                displayMostVisited();
                break;

            case 7:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

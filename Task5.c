#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *readLongLine() {
    char *line = NULL;
    int size = 0;
    int capacity = 10;
    line = malloc(capacity);
    if (line == NULL) {
        printf("memory error\n");
        exit(1);
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (size == capacity - 1) {
            capacity = capacity * 2;
            char *temp = realloc(line, capacity);
            if (temp == NULL) {
                printf("memory error\n");
                free(line);
                exit(1);
            }
            line = temp;
        }
        line[size] = ch;
        size++;
    }
    line[size] = '\0';
    return line;
}

void insertLine(char ***linesArray, int *currentSize, int *currentCapacity, int index, char *newText) {
    if (*currentSize == *currentCapacity) {
        int newCapacity = *currentCapacity * 2;
        char **temp = realloc(*linesArray, newCapacity * sizeof(char *));
        if (temp == NULL) {
            printf("memory error\n");
            exit(1);
        }
        *linesArray = temp;
        *currentCapacity = newCapacity;
    }

    for (int i = *currentSize; i > index; i--) {
        (*linesArray)[i] = (*linesArray)[i - 1];
    }

    (*linesArray)[index] = newText;
    *currentSize = *currentSize + 1;
}

void deleteLine(char ***linesArray, int *currentSize, int index) {
    free((*linesArray)[index]);
    for (int i = index; i < *currentSize - 1; i++) {
        (*linesArray)[i] = (*linesArray)[i + 1];
    }
    *currentSize = *currentSize - 1;
}

void printAllLines(char **linesArray, int currentSize) {
    for (int i = 0; i < currentSize; i++) {
        printf("%s\n", linesArray[i]);
    }
}

void shrinkToFit(char ***linesArray, int currentSize) {
    char **temp = realloc(*linesArray, currentSize * sizeof(char *));
    if (temp == NULL) {
        printf("memory error\n");
        exit(1);
    }
    *linesArray = temp;
}

void saveToFile(char **linesArray, int currentSize, char *fileName) {
    FILE *file = fopen(fileName, "w");
    if (file == NULL) {
        printf("file error\n");
        return;
    }
    for (int i = 0; i < currentSize; i++) {
        fprintf(file, "%s\n", linesArray[i]);
    }
    fclose(file);
}

void freeAll(char **linesArray, int currentSize) {
    for (int i = 0; i < currentSize; i++) {
        free(linesArray[i]);
    }
    free(linesArray);
}

char **loadFromFile(int *currentSize, int *currentCapacity, char *fileName) {
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        printf("file error\n");
        return NULL;
    }

    *currentCapacity = 10;
    char **linesArray = malloc(*currentCapacity * sizeof(char *));
    if (linesArray == NULL) {
        printf("memory error\n");
        exit(1);
    }

    *currentSize = 0;
    char buffer[1000];
    while (fgets(buffer, sizeof(buffer), file)) {
        int length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
        }

        char *text = malloc(length + 1);
        if (text == NULL) {
            printf("memory error\n");
            exit(1);
        }
        strcpy(text, buffer);

        if (*currentSize == *currentCapacity) {
            int newCapacity = *currentCapacity * 2;
            char **temp = realloc(linesArray, newCapacity * sizeof(char *));
            if (temp == NULL) {
                printf("memory error\n");
                exit(1);
            }
            linesArray = temp;
            *currentCapacity = newCapacity;
        }

        linesArray[*currentSize] = text;
        *currentSize = *currentSize + 1;
    }

    fclose(file);
    return linesArray;
}

int main() {
    int currentCapacity = 10;
    int currentSize = 0;

    char **linesArray = malloc(currentCapacity * sizeof(char *));
    if (linesArray == NULL) {
        printf("memory error\n");
        return 1;
    }

    while (1) {
        int choice;
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            char *newText = readLongLine();
            insertLine(&linesArray, &currentSize, &currentCapacity, currentSize, newText);
        }

        if (choice == 2) {
            int index;
            scanf("%d", &index);
            getchar();
            if (index >= 0 && index < currentSize) {
                char *newText = readLongLine();
                insertLine(&linesArray, &currentSize, &currentCapacity, index, newText);
            }
        }

        if (choice == 3) {
            int index;
            scanf("%d", &index);
            getchar();
            if (index >= 0 && index < currentSize) {
                deleteLine(&linesArray, &currentSize, index);
            }
        }

        if (choice == 4) {
            printAllLines(linesArray, currentSize);
        }

        if (choice == 5) {
            shrinkToFit(&linesArray, currentSize);
        }

        if (choice == 6) {
            char fileName[100];
            scanf("%s", fileName);
            saveToFile(linesArray, currentSize, fileName);
        }

        if (choice == 7) {
            char fileName[100];
            scanf("%s", fileName);
            int newSize, newCapacity;
            char **newArray = loadFromFile(&newSize, &newCapacity, fileName);
            if (newArray != NULL) {
                freeAll(linesArray, currentSize);
                linesArray = newArray;
                currentSize = newSize;
                currentCapacity = newCapacity;
            }
        }

        if (choice == 8) {
            freeAll(linesArray, currentSize);
            break;
        }
    }

    return 0;
}

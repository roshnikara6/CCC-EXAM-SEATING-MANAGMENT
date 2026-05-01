#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

int students[MAX];
int used[MAX];
int totalStudents = 0;

int rooms;
int seatsPerRoom;
int rows, cols;

int arrangement[10][MAX];

// ================= SAFE CHECK =================
int isSafe(int room, int pos, int k) {
    int r = pos / cols;
    int c = pos % cols;

    // Left check
    if (c > 0) {
        int left = arrangement[room][pos - 1];
        if (students[left] == students[k])
            return 0;
    }

    // Top check
    if (r > 0) {
        int top = arrangement[room][pos - cols];
        if (students[top] == students[k])
            return 0;
    }

    return 1;
}

// ================= BACKTRACKING =================
int solve(int pos) {
    if (pos == totalStudents)
        return 1;

    int room = pos / seatsPerRoom;
    int seat = pos % seatsPerRoom;

    int i;
    for (i = 0; i < totalStudents; i++) {
        if (!used[i]) {
            if (isSafe(room, seat, i)) {
                used[i] = 1;
                arrangement[room][seat] = i;

                if (solve(pos + 1))
                    return 1;

                used[i] = 0; // backtrack
            }
        }
    }
    return 0;
}

// ================= INPUT + AUTO GENERATE =================
void inputData() {
    int subjects, i, j, count;

    totalStudents = 0;

    printf("Enter number of subjects: ");
    scanf("%d", &subjects);

    for (i = 1; i <= subjects; i++) {
        printf("Enter number of students in subject %d: ", i);
        scanf("%d", &count);

        for (j = 0; j < count; j++) {
            students[totalStudents++] = i;
        }
    }

    printf("Enter number of rooms: ");
    scanf("%d", &rooms);

    seatsPerRoom = (totalStudents + rooms - 1) / rooms;

    rows = (int)sqrt(seatsPerRoom);
    cols = (seatsPerRoom + rows - 1) / rows;

    printf("\nAuto layout per room: %d x %d\n", rows, cols);

    for (i = 0; i < totalStudents; i++)
        used[i] = 0;

    if (solve(0))
        printf("\nSeating generated successfully!\n");
    else
        printf("\nNo valid arrangement possible!\n");
}

// ================= DISPLAY =================
void display() {
    int i, j, k;

    printf("\nSeating Arrangement:\n");

    for (i = 0; i < rooms; i++) {
        printf("\nRoom %d:\n", i + 1);

        for (j = 0; j < rows; j++) {
            for (k = 0; k < cols; k++) {
                int pos = i * seatsPerRoom + j * cols + k;

                if (pos < totalStudents) {
                    int idx = arrangement[i][j * cols + k];
                    printf("S%d\t", students[idx]);
                }
            }
            printf("\n");
        }
    }
}

// ================= FILE SAVE =================
void saveToFile() {
    FILE *fp = fopen("seating.txt", "a");  // append mode

    int i, j, k;

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    fprintf(fp, "\n============================\n");
    fprintf(fp, "NEW SEATING ARRANGEMENT\n");
    fprintf(fp, "============================\n");

    for (i = 0; i < rooms; i++) {
        fprintf(fp, "\nRoom %d:\n", i + 1);

        for (j = 0; j < rows; j++) {
            for (k = 0; k < cols; k++) {
                int pos = i * seatsPerRoom + j * cols + k;

                if (pos < totalStudents) {
                    int idx = arrangement[i][j * cols + k];
                    fprintf(fp, "S%d\t", students[idx]);
                }
            }
            fprintf(fp, "\n");
        }
    }

    fclose(fp);
    printf("\nSaved to seating.txt\n");
}

// ================= MENU =================
void menu() {
    int choice;

    while (1) {
        printf("\n===== EXAM SEATING SYSTEM =====\n");
        printf("1. Enter Data (Auto Generate Seating)\n");
        printf("2. Display Seating\n");
        printf("3. Save to File\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                inputData();
                break;

            case 2:
                display();
                break;

            case 3:
                saveToFile();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }
}

// ================= MAIN =================
int main() {
    menu();
    return 0;
}

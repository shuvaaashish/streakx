#include "habits.h"
void addHabit(Habit habits[], int *habitCount) {
    Habit newHabit;
    int i;
    int maxId = 0;

    if (*habitCount >= 50) {
        printf(YELLOW "\nWarning: Maximum habit limit reached (50).\n" RESET);
        return;
    }

    for (i = 0; i < *habitCount; i++) {
        if (habits[i].id > maxId) {
            maxId = habits[i].id;
        }
    }

    newHabit.id = maxId + 1;
    newHabit.streak = 0;
    newHabit.best_streak = 0;
    strcpy(newHabit.last_done, "");

    printf("Enter habit name: ");
    scanf(" %49[^\n]", newHabit.name);

    printf("Enter category: ");
    scanf(" %19[^\n]", newHabit.category);

    habits[*habitCount] = newHabit;
    (*habitCount)++;

    printf(GREEN "Habit added successfully! (ID: %d)\n" RESET, newHabit.id);
}
void displayHabits(Habit habits[], int habitCount) {
    int i;

    if (habitCount == 0) {
        printf(YELLOW "\nNo habits found.\n" RESET);
        return;
    }

    printf("\n%-5s %-25s %-15s %-8s %-12s %-12s\n",
           "ID", "Name", "Category", "Streak", "Best Streak", "Last Done");
    printf("-------------------------------------------------------------------------------\n");

    for (i = 0; i < habitCount; i++) {
        printf("%-5d %-25s %-15s %-8d %-12d %-12s\n",
               habits[i].id,
               habits[i].name,
               habits[i].category,
               habits[i].streak,
               habits[i].best_streak,
               strlen(habits[i].last_done) == 0 ? "-" : habits[i].last_done);
    }
}

int findHabitIndexByName(Habit habits[], int habitCount, const char name[]) {
    int i;
    int j;
    int k;
    int p;
    int q;
    int len1;
    int len2;
    char a[50];
    char b[50];
    int start1;
    int start2;
    int end1;
    int end2;
    char ch;

    for (i = 0; i < habitCount; i++) {
        len1 = (int)strlen(habits[i].name);
        len2 = (int)strlen(name);

        start1 = 0;
        while (start1 < len1 && habits[i].name[start1] == ' ') {
            start1++;
        }
        end1 = len1 - 1;
        while (end1 >= start1 && habits[i].name[end1] == ' ') {
            end1--;
        }

        start2 = 0;
        while (start2 < len2 && name[start2] == ' ') {
            start2++;
        }
        end2 = len2 - 1;
        while (end2 >= start2 && name[end2] == ' ') {
            end2--;
        }

        j = 0;
        p = start1;
        while (p <= end1 && j < 49) {
            ch = habits[i].name[p];
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch + ('a' - 'A'));
            }
            a[j] = ch;
            j++;
            p++;
        }
        a[j] = '\0';

        k = 0;
        q = start2;
        while (q <= end2 && k < 49) {
            ch = name[q];
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch + ('a' - 'A'));
            }
            b[k] = ch;
            k++;
            q++;
        }
        b[k] = '\0';

        if (strcmp(a, b) == 0) {
            return i;
        }
    }

    return -1;
}

int findHabitIndexById(Habit habits[], int habitCount, int id) {
    int i;

    for (i = 0; i < habitCount; i++) {
        if (habits[i].id == id) {
            return i;
        }
    }

    return -1;
}
void searchHabitByName(Habit habits[], int habitCount) {
    char name[50];
    int index;

    if (habitCount == 0) {
        printf(YELLOW "\nNo habits available to search.\n" RESET);
        return;
    }

    printf("Enter habit name to search: ");
    scanf(" %49[^\n]", name);

    index = findHabitIndexByName(habits, habitCount, name);

    if (index == -1) {
        printf(YELLOW "Habit not found.\n" RESET);
        return;
    }

    printf(GREEN "Habit found!\n" RESET);
    printf("ID: %d\n", habits[index].id);
    printf("Name: %s\n", habits[index].name);
    printf("Category: %s\n", habits[index].category);
    printf("Current Streak: %d\n", habits[index].streak);
    printf("Best Streak: %d\n", habits[index].best_streak);
    printf("Last Done: %s\n",
           strlen(habits[index].last_done) == 0 ? "-" : habits[index].last_done);
}
void updateHabit(Habit habits[], int habitCount) {
    int id;
    int index;
    int choice;

    if (habitCount == 0) {
        printf(YELLOW "\nNo habits available to update.\n" RESET);
        return;
    }

    printf("Enter habit ID to update: ");
    scanf("%d", &id);

    index = findHabitIndexById(habits, habitCount, id);

    if (index == -1) {
        printf(YELLOW "Habit ID not found.\n" RESET);
        return;
    }

    printf("1. Update Name\n");
    printf("2. Update Category\n");
    printf("Choose update option: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter new habit name: ");
            scanf(" %49[^\n]", habits[index].name);
            printf(GREEN "Habit name updated successfully!\n" RESET);
            break;
        case 2:
            printf("Enter new category: ");
            scanf(" %19[^\n]", habits[index].category);
            printf(GREEN "Habit category updated successfully!\n" RESET);
            break;
        default:
            printf(YELLOW "Invalid choice. No changes made.\n" RESET);
            break;
    }
}
void deleteHabit(Habit habits[], int *habitCount, DailyLog logs[], int *logCount) {
    int id;
    int index;
    int i;
    int newCount = 0;

    if (*habitCount == 0) {
        printf(YELLOW "\nNo habits available to delete.\n" RESET);
        return;
    }

    printf("Enter habit ID to delete: ");
    scanf("%d", &id);

    index = findHabitIndexById(habits, *habitCount, id);

    if (index == -1) {
        printf(YELLOW "Habit ID not found.\n" RESET);
        return;
    }

    for (i = index; i < *habitCount - 1; i++) {
        habits[i] = habits[i + 1];
    }

    (*habitCount)--;

    for (i = 0; i < *logCount; i++) {
        if (logs[i].habit_id != id) {
            logs[newCount] = logs[i];
            newCount++;
        }
    }
    *logCount = newCount;

    printf(GREEN "Habit deleted successfully!\n" RESET);
}

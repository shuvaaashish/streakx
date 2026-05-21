#include "habits.h"
//gcc main.c habits.c tracker.c fileio.c -o streakx && ./streakx
int getNextLogId(DailyLog logs[], int logCount) {
    int i;
    int maxId = 0;
    for (i = 0; i < logCount; i++) {
        if (logs[i].log_id > maxId) {
            maxId = logs[i].log_id;
        }
    }

    return maxId + 1;
}
void showMenu() {
    printf(RED "\n============================================ STREAKX ====================================================\n" RESET);
    printf("1. Add habit\n");
    printf("2. Display all habits\n");
    printf("3. Search habit by name\n");
    printf("4. Update habit name or category\n");
    printf("5. Delete habit\n");
    printf("6. Mark habit as done today\n");
    printf("7. Weekly report\n");
    printf("8. Logout\n");
    printf("0. Exit and save\n");
    printf("Choose an option: ");
}
int main() {
    Habit habits[50];
    DailyLog logs[500];
    char currentUser[30];
    int habitCount = 0;
    int logCount = 0;
    int nextLogId = 1;
    int choice;
    int logoutRequested;
    int exitProgram = 0;

    while(!exitProgram) {
        if(!loginUser(currentUser)) {
            return 0;
        }
        loadHabitsForUser(currentUser, habits, &habitCount);
        loadLogsForUser(currentUser, logs, &logCount);
        nextLogId = getNextLogId(logs, logCount);
        printf(GREEN "Welcome, %s!\n" RESET, currentUser);
        logoutRequested = 0;
        do {
            showMenu();
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    addHabit(habits, &habitCount);
                    saveHabitsForUser(currentUser, habits, habitCount);
                    break;
                case 2:
                    displayHabits(habits, habitCount);
                    break;
                case 3:
                    searchHabitByName(habits, habitCount);
                    break;
                case 4:
                    updateHabit(habits, habitCount);
                    saveHabitsForUser(currentUser, habits, habitCount);
                    break;
                case 5:
                    deleteHabit(habits, &habitCount, logs, &logCount);
                    saveHabitsForUser(currentUser, habits, habitCount);
                    saveLogsForUser(currentUser, logs, logCount);
                    break;
                case 6:
                    markHabitDoneToday(habits, habitCount, logs, &logCount, &nextLogId);
                    saveHabitsForUser(currentUser, habits, habitCount);
                    saveLogsForUser(currentUser, logs, logCount);
                    break;
                case 7:
                    weeklyReport(habits, habitCount, logs, logCount);
                    break;
                case 8:
                    saveHabitsForUser(currentUser, habits, habitCount);
                    saveLogsForUser(currentUser, logs, logCount);
                    printf(GREEN "Logged out successfully.\n" RESET);
                    logoutRequested = 1;
                    break;
                case 0:
                    saveHabitsForUser(currentUser, habits, habitCount);
                    saveLogsForUser(currentUser, logs, logCount);
                    printf(GREEN "Data saved. Goodbye!\n" RESET);
                    exitProgram = 1;
                    break;
                default:
                    printf(YELLOW "Invalid choice. Please try again.\n" RESET);
                    break;
            }
        } while(!logoutRequested && !exitProgram);
    }

    return 0;
}

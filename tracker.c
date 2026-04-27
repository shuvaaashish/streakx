#include "habits.h"

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void getTodayDate(char dateStr[15]) {
    time_t now = time(NULL);
    struct tm *today = localtime(&now);

    if (today == NULL) {
        strcpy(dateStr, "1970-01-01");
        return;
    }

    strftime(dateStr, 15, "%Y-%m-%d", today);
}

static time_t convertDateToTime(const char *dateStr) {
    int year;
    int month;
    int day;
    struct tm dateInfo;

    if (sscanf(dateStr, "%d-%d-%d", &year, &month, &day) != 3) {
        return (time_t)-1;
    }

    dateInfo.tm_year = year - 1900;
    dateInfo.tm_mon = month - 1;
    dateInfo.tm_mday = day;
    dateInfo.tm_hour = 0;
    dateInfo.tm_min = 0;
    dateInfo.tm_sec = 0;
    dateInfo.tm_isdst = -1;

    return mktime(&dateInfo);
}

int daysBetweenDates(const char *dateA, const char *dateB) {
    time_t timeA;
    time_t timeB;
    double seconds;

    timeA = convertDateToTime(dateA);
    timeB = convertDateToTime(dateB);

    if (timeA == (time_t)-1 || timeB == (time_t)-1) {
        return 99999;
    }

    seconds = difftime(timeB, timeA);
    return (int)(seconds / (60 * 60 * 24));
}

int isYesterday(const char *lastDate, const char *todayDate) {
    if (strlen(lastDate) == 0) {
        return 0;
    }

    if (daysBetweenDates(lastDate, todayDate) == 1) {
        return 1;
    }

    return 0;
}

static void addCompletionLog(DailyLog logs[], int *logCount, int *nextLogId, int habitId, const char *dateStr) {
    if (*logCount >= 500) {
        printf(YELLOW "Warning: Log limit reached (500). Habit updated but log not stored.\n" RESET);
        return;
    }

    logs[*logCount].log_id = *nextLogId;
    logs[*logCount].habit_id = habitId;
    strcpy(logs[*logCount].date, dateStr);
    logs[*logCount].completed = 1;

    (*logCount)++;
    (*nextLogId)++;
}

void markHabitDoneToday(Habit habits[], int habitCount, DailyLog logs[], int *logCount, int *nextLogId) {
    int id;
    int index;
    char today[15];

    if (habitCount == 0) {
        printf(YELLOW "\nNo habits available to mark.\n" RESET);
        return;
    }

    printf("Enter habit ID to mark as done: ");
    scanf("%d", &id);

    index = findHabitIndexById(habits, habitCount, id);

    if (index == -1) {
        printf(YELLOW "Habit ID not found.\n" RESET);
        return;
    }

    getTodayDate(today);

    if (strcmp(habits[index].last_done, today) == 0) {
        printf(YELLOW "Already done today. Keep going!\n" RESET);
        return;
    }

    if (isYesterday(habits[index].last_done, today)) {
        habits[index].streak = habits[index].streak + 1;
    } else {
        habits[index].streak = 1;
        if (strlen(habits[index].last_done) > 0) {
            printf(YELLOW "Streak restarted. Today is a fresh start!\n" RESET);
        }
    }

    if (habits[index].streak > habits[index].best_streak) {
        habits[index].best_streak = habits[index].streak;
    }

    strcpy(habits[index].last_done, today);
    addCompletionLog(logs, logCount, nextLogId, habits[index].id, today);

    printf(GREEN "Habit marked done for today! Current streak: %d\n" RESET, habits[index].streak);
}

void weeklyReport(Habit habits[], int habitCount, DailyLog logs[], int logCount) {
    int i;
    int j;
    int count;
    int diff;
    char today[15];

    if (habitCount == 0) {
        printf(YELLOW "\nNo habits available for report.\n" RESET);
        return;
    }

    getTodayDate(today);

    printf("\nWeekly Report (last 7 days)\n");
    printf("-----------------------------------------------------------------------------------------------\n");

    for (i = 0; i < habitCount; i++) {
        count = 0;

        for (j = 0; j < logCount; j++) {
            if (logs[j].habit_id == habits[i].id && logs[j].completed == 1) {
                diff = daysBetweenDates(logs[j].date, today);
                if (diff >= 0 && diff <= 6) {
                    count++;
                }
            }
        }

        printf("Habit: %-25s | Completed: %d time(s)\n", habits[i].name, count);
    }
}

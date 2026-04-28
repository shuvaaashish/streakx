#include "habits.h"

void getDateDaysAgo(char dateStr[15], int daysAgo) {
    time_t now;//1970-01-01 dekhi aaile samma ko time lina lai
    time_t target;//same ya pani
    struct tm *dayPtr;//
    now =time(NULL);//aaba 1970-01-01 dekhi aaile samma ko time in seconds aayxa
    target = now - ((time_t)daysAgo *86400);//now lai days ago ghatara rakhni ani 1970-01-01 dekhi 2 din agadi samma jati seconds hunxa teti store garxa
    // Target (giant seconds) lai computer ko clock coordinate bata human le bujhni 
    // Year, Month, Day bhayeko "folder" (struct tm) ma convert garxa ani dayPtr le tyo folder lai point garxa
    dayPtr = localtime(&target);
    strftime(dateStr, 15, "%Y-%m-%d", dayPtr);//datestr ma tyo date rakhdinxa
}

void getTodayDate(char dateStr[15]) {
    getDateDaysAgo(dateStr, 0);//day 0 huda aaja ko date aayo 
}

/*dateStr = 2026-04-25, dayCount = 7, assume today = 2026-04-27
dayOffset 0 → dateToCheck = 2026-04-27 (no)
dayOffset 1 → dateToCheck = 2026-04-26 (no)
dayOffset 2 → dateToCheck = 2026-04-25 (yes) → returns 1
So this function simply answers:
“Is this date within the last N days?”*/
int isDateInLastNDays(const char *dateStr, int dayCount) {
    int dayOffset;
    char dateToCheck[15];
    for (dayOffset = 0; dayOffset < dayCount; dayOffset++) {
        getDateDaysAgo(dateToCheck, dayOffset);
        if (strcmp(dateStr, dateToCheck) == 0) {
            return 1;
        }
    }
    return 0;
}

int isYesterday(const char *lastDate) {
    char yesterday[15];
    if(strlen(lastDate) == 0) {
        return 0;
    }
    getDateDaysAgo(yesterday, 1);
    return strcmp(lastDate, yesterday)== 0;
}

/*Assume before call:

*logCount = 3
*nextLogId = 10
habitId = 5
dateStr = "2026-04-27"
So function writes at logs[3] (4th slot):

logs[3].log_id = 10
logs[3].habit_id = 5
logs[3].date = "2026-04-27"
logs[3].completed = 1
Then increments:

*logCount becomes 4
*nextLogId becomes 11*/
void addCompletionLog(DailyLog logs[], int *logCount, int *nextLogId, int habitId, const char *dateStr) {
    logs[*logCount].log_id = *nextLogId;
    logs[*logCount].habit_id = habitId;
    strcpy(logs[*logCount].date,dateStr);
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
    index = findHabitIndexById(habits,habitCount,id);
    if (index == -1) {
        printf(YELLOW "Habit ID not found.\n" RESET);
        return;
    }
    getTodayDate(today);
    if (strcmp(habits[index].last_done, today) == 0) {
        printf(YELLOW "Already done today. Keep going!\n" RESET);
        return;
    }

    if (isYesterday(habits[index].last_done)) {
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
    if (habitCount == 0) {
        printf(YELLOW "\nNo habits available for report.\n" RESET);
        return;
    }
    printf("\nWeekly Report (last 7 days)\n");
    printf("-----------------------------------------------------------------------------------------------\n");

    for (i = 0; i < habitCount; i++) {
        count = 0;

        for (j = 0; j < logCount; j++) {
            if (logs[j].habit_id == habits[i].id)
            {
                if(isDateInLastNDays(logs[j].date, 7))
                {
                    count++;
                }
            }
        }
        printf("Habit: %-25s | Completed: %d time(s)\n", habits[i].name, count);
    }
}

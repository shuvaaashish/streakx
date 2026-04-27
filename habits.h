#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

typedef struct Habit {
    int id;
    char name[50];
    char category[20];
    int streak;
    int best_streak;
    char last_done[15];
} Habit;

typedef struct DailyLog {
    int log_id;
    int habit_id;
    char date[15];
    int completed;
} DailyLog;

typedef struct User {
    char username[30];
    char password[30];
} User;

void clearInputBuffer();
void getTodayDate(char dateStr[15]);
int isYesterday(const char *lastDate, const char *todayDate);
int daysBetweenDates(const char *dateA, const char *dateB);

void addHabit(Habit habits[], int *habitCount);
void displayHabits(Habit habits[], int habitCount);
int findHabitIndexByName(Habit habits[], int habitCount, const char name[]);
int findHabitIndexById(Habit habits[], int habitCount, int id);
void searchHabitByName(Habit habits[], int habitCount);
void updateHabit(Habit habits[], int habitCount);
void deleteHabit(Habit habits[], int *habitCount, DailyLog logs[], int *logCount);
void markHabitDoneToday(Habit habits[], int habitCount, DailyLog logs[], int *logCount, int *nextLogId);
void weeklyReport(Habit habits[], int habitCount, DailyLog logs[], int logCount);

int loadHabits(Habit habits[], int *habitCount);
int saveHabits(Habit habits[], int habitCount);
int loadLogs(DailyLog logs[], int *logCount);
int saveLogs(DailyLog logs[], int logCount);

int loginUser(char username[30]);
int loadHabitsForUser(const char username[], Habit habits[], int *habitCount);
int saveHabitsForUser(const char username[], Habit habits[], int habitCount);
int loadLogsForUser(const char username[], DailyLog logs[], int *logCount);
int saveLogsForUser(const char username[], DailyLog logs[], int logCount);


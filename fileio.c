#include "habits.h"

void makeHabitFileName(const char username[], char fileName[50])
{
    sprintf(fileName,"%s_habits.dat", username);
}
void makeLogFileName(const char username[], char fileName[50]) 
{
    sprintf(fileName,"%s_logs.dat", username);
}

int findUserInFile(const char username[], User *foundUser) {
    FILE *fp;
    User tempUser;
    fp =fopen("users.dat", "rb");
    if(fp==NULL)
    {
        return 0;
    }
    while(!feof(fp)) {
        if(fread(&tempUser,sizeof(User),1, fp)) {
            if (strcmp(tempUser.username,username) == 0) {
                *foundUser = tempUser;
                fclose(fp);
                return 1;
            }
        }
    }
    fclose(fp);
    return 0;
}

int appendUserToFile(User user) {
    FILE *file;
    file=fopen("users.dat", "ab");
    if(file==NULL) {
        printf(YELLOW "Warning: Could not open users.dat for saving.\n" RESET);
        return 0;
    }
    fwrite(&user, sizeof(User), 1, file);
    fclose(file);
    return 1;
}

int loginUser(char username[30]) {
    User storedUser;
    User newUser;
    int wrongAttempts = 0;
    char inputUser[50];
    char inputPass[50];

    while(wrongAttempts < 3) {
        printf(RED "\n=============================================== STREAKX LOGIN =====================================================\n" RESET);
        printf("Username: ");
        scanf("%s",inputUser);
        printf("Password: ");
        scanf("%s",inputPass);

        if(!findUserInFile(inputUser, &storedUser)) {
            strcpy(newUser.username, inputUser);
            strcpy(newUser.password, inputPass);
            if(!appendUserToFile(newUser)) {
                return 0;
            }
            strcpy(username, inputUser);

            printf(GREEN "New account created. Login successful!\n" RESET);
            return 1;
        }

        if (strcmp(storedUser.password, inputPass) == 0) {
            strcpy(username, inputUser);
            printf(GREEN "Login successful!\n" RESET);
            return 1;
        }

        wrongAttempts++;
        if (wrongAttempts < 3) {
            printf(YELLOW "Wrong password. Attempts left: %d\n" RESET, 3 - wrongAttempts);
        }
    }

    printf(YELLOW "Too many wrong attempts. Exiting...\n" RESET);
    return 0;
}

int loadHabitsForUser(const char username[], Habit habits[], int *habitCount) {
    FILE *file;
    char fileName[50];

    *habitCount = 0;
    makeHabitFileName(username, fileName);
    file = fopen(fileName, "rb");

    if (file == NULL) {
        return 0;
    }

    while (!feof(file)) {
        if (*habitCount >= 50) {
            break;
        }

        if (fread(&habits[*habitCount], sizeof(Habit), 1, file) == 1) {
            (*habitCount)++;
        }
    }

    fclose(file);
    return 1;
}

int saveHabitsForUser(const char username[], Habit habits[], int habitCount) {
    FILE *file;
    char fileName[50];

    makeHabitFileName(username, fileName);
    file = fopen(fileName, "wb");
    if (file == NULL) {
        printf(YELLOW "Warning: Could not open %s for saving.\n" RESET, fileName);
        return 0;
    }

    fwrite(habits, sizeof(Habit), habitCount, file);
    fclose(file);

    return 1;
}

int loadLogsForUser(const char username[], DailyLog logs[], int *logCount) {
    FILE *file;
    char fileName[50];

    *logCount = 0;
    makeLogFileName(username, fileName);
    file = fopen(fileName, "rb");

    if (file == NULL) {
        return 0;
    }

    while (!feof(file)) {
        if (*logCount >= 500) {
            break;
        }

        if (fread(&logs[*logCount], sizeof(DailyLog), 1, file) == 1) {
            (*logCount)++;
        }
    }

    fclose(file);
    return 1;
}

int saveLogsForUser(const char username[], DailyLog logs[], int logCount) {
    FILE *file;
    char fileName[50];

    makeLogFileName(username, fileName);
    file = fopen(fileName, "wb");
    if (file == NULL) {
        printf(YELLOW "Warning: Could not open %s for saving.\n" RESET, fileName);
        return 0;
    }

    fwrite(logs, sizeof(DailyLog), logCount, file);
    fclose(file);

    return 1;
}

int loadHabits(Habit habits[], int *habitCount) {
    return loadHabitsForUser("default", habits, habitCount);
}

int saveHabits(Habit habits[], int habitCount) {
    return saveHabitsForUser("default", habits, habitCount);
}

int loadLogs(DailyLog logs[], int *logCount) {
    return loadLogsForUser("default", logs, logCount);
}

int saveLogs(DailyLog logs[], int logCount) {
    return saveLogsForUser("default", logs, logCount);
}
#include "habits.h"

void makeHabitFileName(const char username[], char fileName[50])
{
    sprintf(fileName,"%s_habits.dat", username);
}
void makeLogFileName(const char username[], char fileName[50]) 
{
    sprintf(fileName,"%s_logs.dat", username);
}

int findUserInFile(const char username[], User *foundUser) {
    FILE *fp;
    User tempUser;
    fp =fopen("users.dat", "rb");
    if(fp==NULL)
    {
        return 0;
    }
    while(!feof(fp)) {
        if(fread(&tempUser,sizeof(User),1, fp)) {
            if (strcmp(tempUser.username,username) == 0) {
                *foundUser = tempUser;
                fclose(fp);
                return 1;
            }
        }
    }
    fclose(fp);
    return 0;
}

int appendUserToFile(User user) {
    FILE *file;
    file=fopen("users.dat", "ab");
    if(file==NULL) {
        printf(YELLOW "Warning: Could not open users.dat for saving.\n" RESET);
        return 0;
    }
    fwrite(&user, sizeof(User), 1, file);
    fclose(file);
    return 1;
}

int loginUser(char username[30]) {
    User storedUser;
    User newUser;
    int wrongAttempts = 0;
    char inputUser[50];
    char inputPass[50];

    while(wrongAttempts < 3) {
        printf(RED "\n=============================================== STREAKX LOGIN =====================================================\n" RESET);
        printf("Username: ");
        scanf("%s",inputUser);
        printf("Password: ");
        scanf("%s",inputPass);

        if(!findUserInFile(inputUser, &storedUser)) {
            strcpy(newUser.username, inputUser);
            strcpy(newUser.password, inputPass);
            if(!appendUserToFile(newUser)) {
                return 0;
            }
            strcpy(username, inputUser);

            printf(GREEN "New account created. Login successful!\n" RESET);
            return 1;
        }

        if (strcmp(storedUser.password, inputPass) == 0) {
            strcpy(username, inputUser);
            printf(GREEN "Login successful!\n" RESET);
            return 1;
        }

        wrongAttempts++;
        if (wrongAttempts < 3) {
            printf(YELLOW "Wrong password. Attempts left: %d\n" RESET, 3 - wrongAttempts);
        }
    }

    printf(YELLOW "Too many wrong attempts. Exiting...\n" RESET);
    return 0;
}

int loadHabitsForUser(const char username[], Habit habits[], int *habitCount) {
    FILE *file;
    char fileName[50];

    *habitCount = 0;
    makeHabitFileName(username, fileName);
    file = fopen(fileName, "rb");

    if (file == NULL) {
        return 0;
    }

    while (!feof(file)) {
        if (*habitCount >= 50) {
            break;
        }

        if (fread(&habits[*habitCount], sizeof(Habit), 1, file) == 1) {
            (*habitCount)++;
        }
    }

    fclose(file);
    return 1;
}

int saveHabitsForUser(const char username[], Habit habits[], int habitCount) {
    FILE *file;
    char fileName[50];

    makeHabitFileName(username, fileName);
    file = fopen(fileName, "wb");
    if (file == NULL) {
        printf(YELLOW "Warning: Could not open %s for saving.\n" RESET, fileName);
        return 0;
    }

    fwrite(habits, sizeof(Habit), habitCount, file);
    fclose(file);

    return 1;
}

int loadLogsForUser(const char username[], DailyLog logs[], int *logCount) {
    FILE *file;
    char fileName[50];

    *logCount = 0;
    makeLogFileName(username, fileName);
    file = fopen(fileName, "rb");

    if (file == NULL) {
        return 0;
    }

    while (!feof(file)) {
        if (*logCount >= 500) {
            break;
        }

        if (fread(&logs[*logCount], sizeof(DailyLog), 1, file) == 1) {
            (*logCount)++;
        }
    }

    fclose(file);
    return 1;
}

int saveLogsForUser(const char username[], DailyLog logs[], int logCount) {
    FILE *file;
    char fileName[50];

    makeLogFileName(username, fileName);
    file = fopen(fileName, "wb");
    if (file == NULL) {
        printf(YELLOW "Warning: Could not open %s for saving.\n" RESET, fileName);
        return 0;
    }

    fwrite(logs, sizeof(DailyLog), logCount, file);
    fclose(file);

    return 1;
}

int loadHabits(Habit habits[], int *habitCount) {
    return loadHabitsForUser("default", habits, habitCount);
}

int saveHabits(Habit habits[], int habitCount) {
    return saveHabitsForUser("default", habits, habitCount);
}

int loadLogs(DailyLog logs[], int *logCount) {
    return loadLogsForUser("default", logs, logCount);
}

int saveLogs(DailyLog logs[], int logCount) {
    return saveLogsForUser("default", logs, logCount);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#ifdef _WIN32
#include <windows.h> // For Windows-specific functions
#else
#include <sys/ioctl.h>
#include <unistd.h> // For ioctl and winsize
#endif

#define MAX_USERS 100
#define MAX_APPOINTMENTS 100
#define USERNAME_LEN 50
#define PASSWORD_LEN 50
#define DATE_LEN 20
#define TIME_LEN 10
#define NOTE_LEN 200
#define DESCRIPTION_LEN 150

typedef struct
{
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    bool isDoctor;
    bool isAdmin;
    char description[DESCRIPTION_LEN];
} User;

typedef struct
{
    char patientUsername[USERNAME_LEN];
    char doctorUsername[USERNAME_LEN];
    char date[DATE_LEN];
    char time[TIME_LEN];
    char status[20];
    char notes[NOTE_LEN];
} Appointment;

User users[MAX_USERS];
Appointment appointments[MAX_APPOINTMENTS];
int userCount = 0;
int appointmentCount = 0;

// Utility Functions
void loadUsers()
{
    FILE *fp = fopen("users.txt", "r");
    if (!fp) {
        return;
    }

    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    int isDoctor, isAdmin;
    char description[DESCRIPTION_LEN];
    char line[500];

    while (userCount < MAX_USERS && fgets(line, sizeof(line), fp))
    {
        line[strcspn(line, "\n")] = '\0';
        if (sscanf(line, "%49[^|]|%49[^|]|%d|%d|%149[^\n]",
                   username, password, &isDoctor, &isAdmin, description) == 5)
        {
            strcpy(users[userCount].username, username);
            strcpy(users[userCount].password, password);
            users[userCount].isDoctor = isDoctor;
            users[userCount].isAdmin = isAdmin;
            strcpy(users[userCount].description, description[0] ? description : "No description available");
            userCount++;
        }
    }

    fclose(fp);
}

void saveUsers()
{
    FILE *fp = fopen("users.txt", "w");
    if (!fp) {
        printf("Error: Could not save users file.\n");
        return;
    }
    for (int i = 0; i < userCount; i++)
    {
        fprintf(fp, "%s|%s|%d|%d|%s\n", users[i].username, users[i].password,
                users[i].isDoctor, users[i].isAdmin, users[i].description);
    }
    fclose(fp);
}

void loadAppointments()
{
    FILE *fp = fopen("appointments.txt", "r");
    if (!fp) return;
    while (fscanf(fp, "%s %s %s %s %s %[^\n]", appointments[appointmentCount].patientUsername,
                  appointments[appointmentCount].doctorUsername,
                  appointments[appointmentCount].date,
                  appointments[appointmentCount].time,
                  appointments[appointmentCount].status,
                  appointments[appointmentCount].notes) == 6)
    {
        appointmentCount++;
    }
    fclose(fp);
}

void saveAppointments()
{
    FILE *fp = fopen("appointments.txt", "w");
    for (int i = 0; i < appointmentCount; i++)
    {
        fprintf(fp, "%s %s %s %s %s %s\n", appointments[i].patientUsername,
                appointments[i].doctorUsername,
                appointments[i].date,
                appointments[i].time,
                appointments[i].status,
                appointments[i].notes);
    }
    fclose(fp);
}

bool login(char username[], char password[])
{
    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0)
        {
            return true;
        }
    }
    return false;
}

void registerUser(bool isDoctor)
{
    char username[USERNAME_LEN], password[PASSWORD_LEN], description[DESCRIPTION_LEN];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 20) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Register New User ---\n", leftPadding, "");
    printf("%*sEnter new username: ", leftPadding, "");
    scanf("%s", username);
    printf("%*sEnter new password: ", leftPadding, "");
    scanf("%s", password);

    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, username) == 0)
        {
            printf("%*sUsername already exists.\n", leftPadding, "");
            return;
        }
    }

    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, password);
    users[userCount].isDoctor = isDoctor;
    users[userCount].isAdmin = false;

    if (isDoctor) {
        printf("%*sEnter doctor specialization (e.g., Cardiologist, 5 years experience): ", leftPadding, "");
        getchar();
        fgets(description, DESCRIPTION_LEN, stdin);
        description[strcspn(description, "\n")] = '\0';
        strcpy(users[userCount].description, description[0] ? description : "No specialization provided");
    } else {
        strcpy(users[userCount].description, "Patient");
    }

    userCount++;
    saveUsers();
    printf("%*sRegistration successful.\n", leftPadding, "");
}

// Patient Functions
void viewDoctors()
{
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 18) / 2; // Width of "--- Doctor List ---" is 18

    printf("\n");
    printf("%*s--- Doctor List ---\n", leftPadding, "");
    printf("%*s=================================================\n", leftPadding, "");
    bool doctorFound = false;

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].isDoctor)
        {
            printf("%*sDoctor: %s\n", leftPadding, "", users[i].username);
            printf("%*sSpecialization: %s\n", leftPadding, "", users[i].description);
            printf("%*s-------------------------------------------------\n", leftPadding, "");
            doctorFound = true;
        }
    }

    if (!doctorFound) {
        printf("%*sNo doctors available at the moment.\n", leftPadding, "");
    }
    printf("%*s=================================================\n", leftPadding, "");
}

void bookAppointment(char patientUsername[])
{
    char doctorUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Book Appointment ---\n", leftPadding, "");
    viewDoctors();
    printf("%*sEnter doctor username: ", leftPadding, "");
    scanf("%s", doctorUsername);
    printf("%*sEnter date (YYYY-MM-DD): ", leftPadding, "");
    scanf("%s", date);
    printf("%*sEnter time (HH:MM): ", leftPadding, "");
    scanf("%s", time);

    strcpy(appointments[appointmentCount].patientUsername, patientUsername);
    strcpy(appointments[appointmentCount].doctorUsername, doctorUsername);
    strcpy(appointments[appointmentCount].date, date);
    strcpy(appointments[appointmentCount].time, time);
    strcpy(appointments[appointmentCount].status, "Scheduled");
    strcpy(appointments[appointmentCount].notes, "None");
    appointmentCount++;
    saveAppointments();
    printf("%*sAppointment booked successfully.\n", leftPadding, "");
}

void cancelAppointment(char username[])
{
    char date[DATE_LEN], time[TIME_LEN];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Cancel Appointment ---\n", leftPadding, "");
    printf("%*sEnter date of appointment to cancel: ", leftPadding, "");
    scanf("%s", date);
    printf("%*sEnter time: ", leftPadding, "");
    scanf("%s", time);

    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].patientUsername, username) == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0)
        {
            strcpy(appointments[i].status, "Cancelled");
            saveAppointments();
            printf("%*sAppointment cancelled.\n", leftPadding, "");
            return;
        }
    }
    printf("%*sAppointment not found.\n", leftPadding, "");
}

void rescheduleAppointment(char username[])
{
    char date[DATE_LEN], time[TIME_LEN], newDate[DATE_LEN], newTime[TIME_LEN];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Reschedule Appointment ---\n", leftPadding, "");
    printf("%*sEnter current date: ", leftPadding, "");
    scanf("%s", date);
    printf("%*sEnter current time: ", leftPadding, "");
    scanf("%s", time);
    printf("%*sEnter new date: ", leftPadding, "");
    scanf("%s", newDate);
    printf("%*sEnter new time: ", leftPadding, "");
    scanf("%s", newTime);

    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].patientUsername, username) == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0)
        {
            strcpy(appointments[i].date, newDate);
            strcpy(appointments[i].time, newTime);
            saveAppointments();
            printf("%*sAppointment rescheduled.\n", leftPadding, "");
            return;
        }
    }
    printf("%*sAppointment not found.\n", leftPadding, "");
}

void viewAppointmentHistory(char username[])
{
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 23) / 2; // Width of "--- Appointment History ---" is 23

    printf("\n");
    printf("%*s--- Appointment History ---\n", leftPadding, "");
    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].patientUsername, username) == 0)
        {
            printf("%*sDoctor: %s | Date: %s | Time: %s | Status: %s | Notes: %s\n",
                   leftPadding, "", appointments[i].doctorUsername,
                   appointments[i].date, appointments[i].time,
                   appointments[i].status, appointments[i].notes);
        }
    }
}

void changePassword(char username[])
{
    char newPassword[PASSWORD_LEN];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Change Password ---\n", leftPadding, "");
    printf("%*sEnter new password: ", leftPadding, "");
    scanf("%s", newPassword);

    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, username) == 0)
        {
            if (strcmp(users[i].password, newPassword) == 0)
            {
                printf("%*sNew password cannot be same as old password.\n", leftPadding, "");
                return;
            }
            strcpy(users[i].password, newPassword);
            saveUsers();
            printf("%*sPassword changed successfully.\n", leftPadding, "");
            return;
        }
    }
}

// Doctor Functions
void viewAppointments(char doctorUsername[])
{
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of "--- Your Appointments ---" is 22

    printf("\n");
    printf("%*s--- Your Appointments ---\n", leftPadding, "");
    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].doctorUsername, doctorUsername) == 0)
        {
            printf("%*sPatient: %s | Date: %s | Time: %s | Status: %s | Notes: %s\n",
                   leftPadding, "", appointments[i].patientUsername,
                   appointments[i].date, appointments[i].time,
                   appointments[i].status, appointments[i].notes);
        }
    }
}

void updateAppointmentStatus(char doctorUsername[])
{
    char patientUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN], status[20];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Update Appointment Status ---\n", leftPadding, "");
    printf("%*sEnter patient username: ", leftPadding, "");
    scanf("%s", patientUsername);
    printf("%*sEnter date: ", leftPadding, "");
    scanf("%s", date);
    printf("%*sEnter time: ", leftPadding, "");
    scanf("%s", time);
    printf("%*sEnter new status (Completed/Cancelled): ", leftPadding, "");
    scanf("%s", status);

    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].doctorUsername, doctorUsername) == 0 &&
            strcmp(appointments[i].patientUsername, patientUsername) == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0)
        {
            strcpy(appointments[i].status, status);
            saveAppointments();
            printf("%*sStatus updated successfully.\n", leftPadding, "");
            return;
        }
    }
    printf("%*sAppointment not found.\n", leftPadding, "");
}

void addNotes(char doctorUsername[])
{
    char patientUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN], note[NOTE_LEN];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Add Notes ---\n", leftPadding, "");
    printf("%*sEnter patient username: ", leftPadding, "");
    scanf("%s", patientUsername);
    printf("%*sEnter date: ", leftPadding, "");
    scanf("%s", date);
    printf("%*sEnter time: ", leftPadding, "");
    scanf("%s", time);
    printf("%*sEnter notes: ", leftPadding, "");
    getchar();
    fgets(note, NOTE_LEN, stdin);
    note[strcspn(note, "\n")] = '\0';

    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].doctorUsername, doctorUsername) == 0 &&
            strcmp(appointments[i].patientUsername, patientUsername) == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0)
        {
            strcpy(appointments[i].notes, note);
            saveAppointments();
            printf("%*sNotes added successfully.\n", leftPadding, "");
            return;
        }
    }
    printf("%*sAppointment not found.\n", leftPadding, "");
}

// Admin Functions
void manageUsers()
{
    int choice;
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 15) / 2; // Width of "--- Manage Users ---" is 15

    while (1)
    {
        printf("\n");
        printf("%*s--- Manage Users ---\n", leftPadding, "");
        printf("%*s1. View User List\n", leftPadding, "");
        printf("%*s2. Add Doctor\n", leftPadding, "");
        printf("%*s3. Remove Doctor\n", leftPadding, "");
        printf("%*s4. Back to Admin Menu\n", leftPadding, "");
        printf("%*sEnter choice: ", leftPadding, "");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("%*sInvalid input! Please enter a number.\n", leftPadding, "");
            printf("%*sEnter choice: ", leftPadding, "");
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            printf("\n");
            printf("%*s--- User List ---\n", leftPadding, "");
            for (int i = 0; i < userCount; i++)
            {
                printf("%*sUsername: %s | Role: %s | Description: %s\n", leftPadding, "",
                       users[i].username,
                       users[i].isAdmin ? "Admin" : (users[i].isDoctor ? "Doctor" : "Patient"),
                       users[i].description);
            }
            break;
        case 2:
            if (userCount >= MAX_USERS) {
                printf("%*sCannot add more doctors. User limit reached (%d).\n", leftPadding, "", MAX_USERS);
                break;
            }
            printf("\n");
            printf("%*s--- Add New Doctor ---\n", leftPadding, "");
            registerUser(true);
            break;
        case 3:
        {
            char username[USERNAME_LEN];
            printf("\n");
            printf("%*s--- Remove Doctor ---\n", leftPadding, "");
            printf("%*sEnter doctor username to remove: ", leftPadding, "");
            scanf("%s", username);
            for (int i = 0; i < userCount; i++)
            {
                if (strcmp(users[i].username, username) == 0 && users[i].isDoctor)
                {
                    for (int j = i; j < userCount - 1; j++)
                    {
                        users[j] = users[j + 1];
                    }
                    userCount--;
                    saveUsers();
                    printf("%*sDoctor removed successfully.\n", leftPadding, "");
                    return;
                }
            }
            printf("%*sDoctor not found.\n", leftPadding, "");
            break;
        }
        case 4:
            return;
        default:
            printf("%*sInvalid choice. Please enter 1-4.\n", leftPadding, "");
        }
        printf("%*sEnter choice: ", leftPadding, "");
    }
}

void manageAppointments()
{
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 20) / 2; // Width of "--- All Appointments ---" is 20

    printf("\n");
    printf("%*s--- All Appointments ---\n", leftPadding, "");
    for (int i = 0; i < appointmentCount; i++)
    {
        printf("%*sPatient: %s | Doctor: %s | Date: %s | Time: %s | Status: %s | Notes: %s\n",
               leftPadding, "", appointments[i].patientUsername,
               appointments[i].doctorUsername,
               appointments[i].date,
               appointments[i].time,
               appointments[i].status,
               appointments[i].notes);
    }
}

void generateReports()
{
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of "--- Appointment Report ---" is 22

    int total = appointmentCount, completed = 0, cancelled = 0;
    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].status, "Completed") == 0) completed++;
        if (strcmp(appointments[i].status, "Cancelled") == 0) cancelled++;
    }
    printf("\n");
    printf("%*s--- Appointment Report ---\n", leftPadding, "");
    printf("%*sTotal Appointments: %d\n", leftPadding, "", total);
    printf("%*sCompleted: %d\n", leftPadding, "", completed);
    printf("%*sCancelled: %d\n", leftPadding, "", cancelled);
}

void adminCancelAppointment()
{
    char patientUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN];
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of prompts

    printf("\n");
    printf("%*s--- Cancel Appointment ---\n", leftPadding, "");
    printf("%*sEnter patient username: ", leftPadding, "");
    scanf("%s", patientUsername);
    printf("%*sEnter date: ", leftPadding, "");
    scanf("%s", date);
    printf("%*sEnter time: ", leftPadding, "");
    scanf("%s", time);

    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].patientUsername, patientUsername) == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0)
        {
            strcpy(appointments[i].status, "Cancelled");
            saveAppointments();
            printf("%*sAppointment cancelled by admin.\n", leftPadding, "");
            return;
        }
    }
    printf("%*sAppointment not found.\n", leftPadding, "");
}

void sendNotifications()
{
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 22) / 2; // Width of "--- Notifications Sent ---" is 22

    printf("\n");
    printf("%*s--- Notifications Sent ---\n", leftPadding, "");
    printf("%*sReminder: Please check your upcoming appointments.\n", leftPadding, "");
}

// Fixed Menus with Input Buffer Handling
void patientMenu(char username[])
{
    int choice;
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 18) / 2; // Width of "--- Patient Menu ---" is 18

    while (1)
    {
        printf("\n");
        printf("%*s--- Patient Menu ---\n", leftPadding, "");
        printf("%*s1. View Doctor List\n", leftPadding, "");
        printf("%*s2. Book Appointment\n", leftPadding, "");
        printf("%*s3. Cancel Appointment\n", leftPadding, "");
        printf("%*s4. Reschedule Appointment\n", leftPadding, "");
        printf("%*s5. View Appointment History\n", leftPadding, "");
        printf("%*s6. Change Password\n", leftPadding, "");
        printf("%*s7. Receive Notifications\n", leftPadding, "");
        printf("%*s8. Logout\n", leftPadding, "");
        printf("%*sEnter choice: ", leftPadding, "");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("%*sInvalid input! Please enter a number.\n", leftPadding, "");
            printf("%*sEnter choice: ", leftPadding, "");
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            viewDoctors();
            break;
        case 2:
            bookAppointment(username);
            break;
        case 3:
            cancelAppointment(username);
            break;
        case 4:
            rescheduleAppointment(username);
            break;
        case 5:
            viewAppointmentHistory(username);
            break;
        case 6:
            changePassword(username);
            break;
        case 7:
            sendNotifications();
            break;
        case 8:
            return;
        default:
            printf("%*sInvalid choice. Please enter 1-8.\n", leftPadding, "");
        }
        printf("%*sEnter choice: ", leftPadding, "");
    }
}

void doctorMenu(char username[])
{
    int choice;
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 16) / 2; // Width of "--- Doctor Menu ---" is 16

    while (1)
    {
        printf("\n");
        printf("%*s--- Doctor Menu ---\n", leftPadding, "");
        printf("%*s1. View Appointments\n", leftPadding, "");
        printf("%*s2. Update Appointment Status\n", leftPadding, "");
        printf("%*s3. Reschedule Appointment\n", leftPadding, "");
        printf("%*s4. Add Notes\n", leftPadding, "");
        printf("%*s5. Change Password\n", leftPadding, "");
        printf("%*s6. Receive Notifications\n", leftPadding, "");
        printf("%*s7. Logout\n", leftPadding, "");
        printf("%*sEnter choice: ", leftPadding, "");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("%*sInvalid input! Please enter a number.\n", leftPadding, "");
            printf("%*sEnter choice: ", leftPadding, "");
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            viewAppointments(username);
            break;
        case 2:
            updateAppointmentStatus(username);
            break;
        case 3:
            rescheduleAppointment(username);
            break;
        case 4:
            addNotes(username);
            break;
        case 5:
            changePassword(username);
            break;
        case 6:
            sendNotifications();
            break;
        case 7:
            return;
        default:
            printf("%*sInvalid choice. Please enter 1-7.\n", leftPadding, "");
        }
        printf("%*sEnter choice: ", leftPadding, "");
    }
}

void adminMenu()
{
    int choice;
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif
    int leftPadding = (cols - 15) / 2; // Width of "--- Admin Menu ---" is 15

    while (1)
    {
        printf("\n");
        printf("%*s--- Admin Menu ---\n", leftPadding, "");
        printf("%*s1. Manage Users\n", leftPadding, "");
        printf("%*s2. Manage Appointments\n", leftPadding, "");
        printf("%*s3. Generate Reports\n", leftPadding, "");
        printf("%*s4. Cancel Appointment\n", leftPadding, "");
        printf("%*s5. Send Notifications\n", leftPadding, "");
        printf("%*s6. Logout\n", leftPadding, "");
        printf("%*sEnter choice: ", leftPadding, "");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("%*sInvalid input! Please enter a number.\n", leftPadding, "");
            printf("%*sEnter choice: ", leftPadding, "");
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            manageUsers();
            break;
        case 2:
            manageAppointments();
            break;
        case 3:
            generateReports();
            break;
        case 4:
            adminCancelAppointment();
            break;
        case 5:
            sendNotifications();
            break;
        case 6:
            return;
        default:
            printf("%*sInvalid choice. Please enter 1-6.\n", leftPadding, "");
        }
        printf("%*sEnter choice: ", leftPadding, "");
    }
}

// Main Function with Updated Dashboard
int main()
{
    // Get terminal size
    int rows, cols;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    rows = w.ws_row;
    cols = w.ws_col;
#endif

    // Calculate total lines for centering (logo + menu)
    int logoLines = 11; // Number of lines in the ASCII art
    int menuLines = 6;  // Number of lines in the menu (including title and prompt)
    int totalLines = logoLines + menuLines + 1; // Add 1 for spacing between logo and menu
    int topPadding = (rows - totalLines) / 2;
    int leftPadding = (cols - 88) / 2; // 88 is the max width of the ASCII art

    // Print top padding
    for (int i = 0; i < topPadding; i++) printf("\n");

    // Print centered ASCII art with justification
    printf("%*s .oooooo..o                     ooo        ooooo             oooooooooo.                       \n", leftPadding, "");
    printf("%*sd8P'    `Y8                     `88.       .888'             `888'   `Y8b                      \n", leftPadding, "");
    printf("%*sY88bo.       .ooooo.   .ooooo.   888b     d'888  oooo    ooo  888      888  .ooooo.   .ooooo.   \n", leftPadding, "");
    printf("%*s `\"Y8888o.  d88' `88b d88' `88b  8 Y88. .P  888   `88.  .8'   888      888 d88' `88b d88' `\"Y8  \n", leftPadding, "");
    printf("%*s     `\"Y88b 888ooo888 888ooo888  8  `888'   888    `88..8'    888      888 888   888 888        \n", leftPadding, "");
    printf("%*soo     .d8P 888    .o 888    .o  8    Y     888     `888'     888     d88' 888   888 888   .o8  \n", leftPadding, "");
    printf("%*s8\"\"88888P'  `Y8bod8P' `Y8bod8P' o8o        o888o     .8'     o888bood8P'   `Y8bod8P' `Y8bod8P'  \n", leftPadding, "");
    printf("%*s                                                 .o..P'                                          \n", leftPadding, "");
    printf("%*s                                                 `Y8P'                                           \n", leftPadding, "");

    // Add spacing between logo and menu
    printf("\n");

    // Print centered menu with justification
    leftPadding = (cols - 27) / 2; // Width of "--- Clinic Appointment System ---" is 27
    printf("%*s--- Clinic Appointment System ---\n", leftPadding, "");
    printf("%*s1. Register as a Patient\n", leftPadding, "");
    printf("%*s2. Admin\n", leftPadding, "");
    printf("%*s3. Log in\n", leftPadding, "");
    printf("%*s4. Logout\n", leftPadding, "");
    printf("%*s5. Exit\n", leftPadding, "");
    printf("%*sEnter choice: ", leftPadding, "");

    loadUsers();
    loadAppointments();

    // Create default admin if not exists
    bool adminExists = false;
    for (int i = 0; i < userCount; i++)
    {
        if (users[i].isAdmin)
        {
            adminExists = true;
            break;
        }
    }
    if (!adminExists && userCount < MAX_USERS)
    {
        strcpy(users[userCount].username, "istiak01");
        strcpy(users[userCount].password, "pass01");
        users[userCount].isDoctor = false;
        users[userCount].isAdmin = true;
        strcpy(users[userCount].description, "System Administrator");
        userCount++;
        saveUsers();
        printf("%*sDefault admin created: username='istiak01', password='pass01'\n", leftPadding, "");
    }

    int choice;
    char username[USERNAME_LEN], password[PASSWORD_LEN];

    while (1)
    {
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("%*sInvalid input! Please enter a number.\n", leftPadding, "");
            printf("%*sEnter choice: ", leftPadding, "");
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            registerUser(false);
            break;
        case 2:
            printf("%*sAdmin Username: ", leftPadding, "");
            if (scanf("%49s", username) != 1) {
                printf("%*sInvalid username input.\n", leftPadding, "");
                while (getchar() != '\n');
                break;
            }
            printf("%*sAdmin Password: ", leftPadding, "");
            if (scanf("%49s", password) != 1) {
                printf("%*sInvalid password input.\n", leftPadding, "");
                while (getchar() != '\n');
                break;
            }
            if (login(username, password))
            {
                int i;
                for (i = 0; i < userCount; i++)
                {
                    if (strcmp(users[i].username, username) == 0 && users[i].isAdmin)
                    {
                        printf("%*sAdmin login successful. Accessing Admin Menu...\n", leftPadding, "");
                        adminMenu();
                        break;
                    }
                }
                if (i == userCount)
                {
                    printf("%*sError: User '%s' is not an admin.\n", (leftPadding - strlen(username)) / 2, "", username);
                }
            }
            else
            {
                printf("%*sInvalid admin credentials. Please use the default admin credentials (username: istiak01, password: pass01) or ensure the user is an admin.\n", leftPadding, "");
            }
            break;
        case 3:
            printf("%*sUsername: ", leftPadding, "");
            if (scanf("%49s", username) != 1) {
                printf("%*sInvalid username input.\n", leftPadding, "");
                while (getchar() != '\n');
                break;
            }
            printf("%*sPassword: ", leftPadding, "");
            if (scanf("%49s", password) != 1) {
                printf("%*sInvalid password input.\n", leftPadding, "");
                while (getchar() != '\n');
                break;
            }
            if (login(username, password))
            {
                int i;
                for (i = 0; i < userCount; i++)
                {
                    if (strcmp(users[i].username, username) == 0)
                    {
                        if (users[i].isAdmin)
                        {
                            printf("%*sAdmin login successful. Accessing Admin Menu...\n", leftPadding, "");
                            adminMenu();
                        }
                        else if (users[i].isDoctor)
                        {
                            printf("%*sDoctor login successful. Accessing Doctor Menu...\n", leftPadding, "");
                            doctorMenu(username);
                        }
                        else
                        {
                            printf("%*sPatient login successful. Accessing Patient Menu...\n", leftPadding, "");
                            patientMenu(username);
                        }
                        break;
                    }
                }
            }
            else
            {
                printf("%*sInvalid credentials. Please check your username and password.\n", leftPadding, "");
            }
            break;
        case 4:
            printf("%*sLogging out...\n", leftPadding, "");
            break;
        case 5:
            saveUsers();
            saveAppointments();
            printf("%*sExiting system. Goodbye!\n", leftPadding, "");
            exit(0);
        default:
            printf("%*sInvalid choice. Please enter 1-5.\n", leftPadding, "");
        }
        printf("%*sEnter choice: ", leftPadding, "");
    }
    return 0;
}

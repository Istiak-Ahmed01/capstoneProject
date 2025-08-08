#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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
        printf("No users file found, starting fresh.\n");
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
    printf("Loaded %d users from file.\n", userCount);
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
    printf("Enter new username: ");
    scanf("%s", username);
    printf("Enter new password: ");
    scanf("%s", password);

    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, username) == 0)
        {
            printf("Username already exists.\n");
            return;
        }
    }

    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, password);
    users[userCount].isDoctor = isDoctor;
    users[userCount].isAdmin = false;
    
    if (isDoctor) {
        printf("Enter doctor specialization (e.g., Cardiologist, 5 years experience): ");
        getchar();
        fgets(description, DESCRIPTION_LEN, stdin);
        description[strcspn(description, "\n")] = '\0';
        strcpy(users[userCount].description, description[0] ? description : "No specialization provided");
    } else {
        strcpy(users[userCount].description, "Patient");
    }
    
    userCount++;
    saveUsers();
    printf("Registration successful.\n");
}

// Patient Functions
void viewDoctors()
{
    printf("\n--- Doctor List ---\n");
    printf("=================================================\n");
    bool doctorFound = false;
    
    for (int i = 0; i < userCount; i++)
    {
        if (users[i].isDoctor)
        {
            printf("Doctor: %s\n", users[i].username);
            printf("Specialization: %s\n", users[i].description);
            printf("-------------------------------------------------\n");
            doctorFound = true;
        }
    }
    
    if (!doctorFound) {
        printf("No doctors available at the moment.\n");
    }
    printf("=================================================\n");
}

void bookAppointment(char patientUsername[])
{
    char doctorUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN];
    viewDoctors();
    printf("Enter doctor username: ");
    scanf("%s", doctorUsername);
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", date);
    printf("Enter time (HH:MM): ");
    scanf("%s", time);

    strcpy(appointments[appointmentCount].patientUsername, patientUsername);
    strcpy(appointments[appointmentCount].doctorUsername, doctorUsername);
    strcpy(appointments[appointmentCount].date, date);
    strcpy(appointments[appointmentCount].time, time);
    strcpy(appointments[appointmentCount].status, "Scheduled");
    strcpy(appointments[appointmentCount].notes, "None");
    appointmentCount++;
    saveAppointments();
    printf("Appointment booked successfully.\n");
}

void cancelAppointment(char username[])
{
    char date[DATE_LEN], time[TIME_LEN];
    printf("Enter date of appointment to cancel: ");
    scanf("%s", date);
    printf("Enter time: ");
    scanf("%s", time);

    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].patientUsername, username) == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0)
        {
            strcpy(appointments[i].status, "Cancelled");
            saveAppointments();
            printf("Appointment cancelled.\n");
            return;
        }
    }
    printf("Appointment not found.\n");
}

void rescheduleAppointment(char username[])
{
    char date[DATE_LEN], time[TIME_LEN], newDate[DATE_LEN], newTime[TIME_LEN];
    printf("Enter current date: ");
    scanf("%s", date);
    printf("Enter current time: ");
    scanf("%s", time);
    printf("Enter new date: ");
    scanf("%s", newDate);
    printf("Enter new time: ");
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
            printf("Appointment rescheduled.\n");
            return;
        }
    }
    printf("Appointment not found.\n");
}

void viewAppointmentHistory(char username[])
{
    printf("\n--- Appointment History ---\n");
    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].patientUsername, username) == 0)
        {
            printf("Doctor: %s | Date: %s | Time: %s | Status: %s | Notes: %s\n",
                   appointments[i].doctorUsername,
                   appointments[i].date,
                   appointments[i].time,
                   appointments[i].status,
                   appointments[i].notes);
        }
    }
}

void changePassword(char username[])
{
    char newPassword[PASSWORD_LEN];
    printf("Enter new password: ");
    scanf("%s", newPassword);

    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, username) == 0)
        {
            if (strcmp(users[i].password, newPassword) == 0)
            {
                printf("New password cannot be same as old password.\n");
                return;
            }
            strcpy(users[i].password, newPassword);
            saveUsers();
            printf("Password changed successfully.\n");
            return;
        }
    }
}

// Doctor Functions
void viewAppointments(char doctorUsername[])
{
    printf("\n--- Your Appointments ---\n");
    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].doctorUsername, doctorUsername) == 0)
        {
            printf("Patient: %s | Date: %s | Time: %s | Status: %s | Notes: %s\n",
                   appointments[i].patientUsername,
                   appointments[i].date,
                   appointments[i].time,
                   appointments[i].status,
                   appointments[i].notes);
        }
    }
}

void updateAppointmentStatus(char doctorUsername[])
{
    char patientUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN], status[20];
    printf("Enter patient username: ");
    scanf("%s", patientUsername);
    printf("Enter date: ");
    scanf("%s", date);
    printf("Enter time: ");
    scanf("%s", time);
    printf("Enter new status (Completed/Cancelled): ");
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
            printf("Status updated successfully.\n");
            return;
        }
    }
    printf("Appointment not found.\n");
}

void addNotes(char doctorUsername[])
{
    char patientUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN], note[NOTE_LEN];
    printf("Enter patient username: ");
    scanf("%s", patientUsername);
    printf("Enter date: ");
    scanf("%s", date);
    printf("Enter time: ");
    scanf("%s", time);
    printf("Enter notes: ");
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
            printf("Notes added successfully.\n");
            return;
        }
    }
    printf("Appointment not found.\n");
}

// Admin Functions
void manageUsers()
{
    int choice;
    while (1)
    {
        printf("\n--- Manage Users ---\n");
        printf("1. View User List\n");
        printf("2. Add Doctor\n");
        printf("3. Remove Doctor\n");
        printf("4. Back to Admin Menu\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            printf("\n--- User List ---\n");
            for (int i = 0; i < userCount; i++)
            {
                printf("Username: %s | Role: %s | Description: %s\n", users[i].username,
                       users[i].isAdmin ? "Admin" : (users[i].isDoctor ? "Doctor" : "Patient"),
                       users[i].description);
            }
            break;
        case 2:
            if (userCount >= MAX_USERS) {
                printf("Cannot add more doctors. User limit reached (%d).\n", MAX_USERS);
                break;
            }
            printf("\n--- Add New Doctor ---\n");
            registerUser(true);
            break;
        case 3:
        {
            char username[USERNAME_LEN];
            printf("\n--- Remove Doctor ---\n");
            printf("Enter doctor username to remove: ");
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
                    printf("Doctor removed successfully.\n");
                    return;
                }
            }
            printf("Doctor not found.\n");
            break;
        }
        case 4:
            return;
        default:
            printf("Invalid choice. Please enter 1-4.\n");
        }
    }
}

void manageAppointments()
{
    printf("\n--- All Appointments ---\n");
    for (int i = 0; i < appointmentCount; i++)
    {
        printf("Patient: %s | Doctor: %s | Date: %s | Time: %s | Status: %s | Notes: %s\n",
               appointments[i].patientUsername,
               appointments[i].doctorUsername,
               appointments[i].date,
               appointments[i].time,
               appointments[i].status,
               appointments[i].notes);
    }
}

void generateReports()
{
    int total = appointmentCount, completed = 0, cancelled = 0;
    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].status, "Completed") == 0) completed++;
        if (strcmp(appointments[i].status, "Cancelled") == 0) cancelled++;
    }
    printf("\n--- Appointment Report ---\n");
    printf("Total Appointments: %d\n", total);
    printf("Completed: %d\n", completed);
    printf("Cancelled: %d\n", cancelled);
}

void adminCancelAppointment()
{
    char patientUsername[USERNAME_LEN], date[DATE_LEN], time[TIME_LEN];
    printf("Enter patient username: ");
    scanf("%s", patientUsername);
    printf("Enter date: ");
    scanf("%s", date);
    printf("Enter time: ");
    scanf("%s", time);

    for (int i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].patientUsername, patientUsername) == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0)
        {
            strcpy(appointments[i].status, "Cancelled");
            saveAppointments();
            printf("Appointment cancelled by admin.\n");
            return;
        }
    }
    printf("Appointment not found.\n");
}

void sendNotifications()
{
    printf("\n--- Notifications Sent ---\n");
    printf("Reminder: Please check your upcoming appointments.\n");
}

// Fixed Menus with Input Buffer Handling
void patientMenu(char username[])
{
    int choice;
    while (1)
    {
        printf("\n--- Patient Menu ---\n");
        printf("1. View Doctor List\n");
        printf("2. Book Appointment\n");
        printf("3. Cancel Appointment\n");
        printf("4. Reschedule Appointment\n");
        printf("5. View Appointment History\n");
        printf("6. Change Password\n");
        printf("7. Receive Notifications\n");
        printf("8. Logout\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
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
            printf("Invalid choice. Please enter 1-8.\n");
        }
    }
}

void doctorMenu(char username[])
{
    int choice;
    while (1)
    {
        printf("\n--- Doctor Menu ---\n");
        printf("1. View Appointments\n");
        printf("2. Update Appointment Status\n");
        printf("3. Reschedule Appointment\n");
        printf("4. Add Notes\n");
        printf("5. Change Password\n");
        printf("6. Receive Notifications\n");
        printf("7. Logout\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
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
            printf("Invalid choice. Please enter 1-7.\n");
        }
    }
}

void adminMenu()
{
    int choice;
    while (1)
    {
        printf("\n--- Admin Menu ---\n");
        printf("1. Manage Users\n");
        printf("2. Manage Appointments\n");
        printf("3. Generate Reports\n");
        printf("4. Cancel Appointment\n");
        printf("5. Send Notifications\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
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
            printf("Invalid choice. Please enter 1-6.\n");
        }
    }
}


// Main Function with Updated Dashboard
int main()
{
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
        printf("Default admin created: username='istiak01', password='pass01'\n");
    }

    int choice;
    char username[USERNAME_LEN], password[PASSWORD_LEN];

    while (1)
    {
        printf("\n--- Clinic Appointment System ---\n");
        printf("1. Register as a Patient\n");
        printf("2. Admin\n");
        printf("3. Log in\n");
        printf("4. Logout\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            registerUser(false);
            break;
        case 2:
            printf("Admin Username: ");
            if (scanf("%49s", username) != 1) {
                printf("Invalid username input.\n");
                while (getchar() != '\n');
                break;
            }
            printf("Admin Password: ");
            if (scanf("%49s", password) != 1) {
                printf("Invalid password input.\n");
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
                        printf("Admin login successful. Accessing Admin Menu...\n");
                        adminMenu();
                        break;
                    }
                }
                if (i == userCount)
                {
                    printf("Error: User '%s' is not an admin.\n", username);
                }
            }
            else
            {
                printf("Invalid admin credentials. Please use the default admin credentials (username: istiak01, password: pass01) or ensure the user is an admin.\n");
            }
            break;
        case 3:
            printf("Username: ");
            if (scanf("%49s", username) != 1) {
                printf("Invalid username input.\n");
                while (getchar() != '\n');
                break;
            }
            printf("Password: ");
            if (scanf("%49s", password) != 1) {
                printf("Invalid password input.\n");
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
                            printf("Admin login successful. Accessing Admin Menu...\n");
                            adminMenu();
                        }
                        else if (users[i].isDoctor)
                        {
                            printf("Doctor login successful. Accessing Doctor Menu...\n");
                            doctorMenu(username);
                        }
                        else
                        {
                            printf("Patient login successful. Accessing Patient Menu...\n");
                            patientMenu(username);
                        }
                        break;
                    }
                }
            }
            else
            {
                printf("Invalid credentials. Please check your username and password.\n");
            }
            break;
        case 4:
            printf("Logging out...\n");
            break;
        case 5:
            saveUsers();
            saveAppointments();
            printf("Exiting system. Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice. Please enter 1-5.\n");
        }
    }
    return 0;
}
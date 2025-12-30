#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define INCIDENTS_FILE "incidents.txt"
#define ALERTS_FILE "alerts.txt"
#define SUMMARY_FILE "summary.txt"
#define ALERT_THRESHOLD 3   // Number of incidents before triggering alert
#define DAYS_RANGE 7        // 7-day summary window

// Structure to store incidents: I use arrays, but this are Strings.
typedef struct {
    char type[20];
    char location[50];
    char description[100];
    char date[30];
} Incident;

// Function to set console text color (for nicer display)
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Utility to get formatted current date/time
void getDate(char *buffer) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buffer, 30, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Function to display a title with formatting
void printHeader(const char *title) {
    setColor(11);
    printf("\n=====================================================\n");
    printf("           %s\n", title);
    printf("=====================================================\n\n");
    setColor(7);
}

// Save an incident to file
void logIncident() {
    Incident inc;
    getDate(inc.date);

    system("cls");
    printHeader("Log New Incident");

    printf("Enter incident type (Fire/Medical/Security): ");
    fgets(inc.type, sizeof(inc.type), stdin);
    inc.type[strcspn(inc.type, "\n")] = 0;

    printf("Enter location: ");
    fgets(inc.location, sizeof(inc.location), stdin);
    inc.location[strcspn(inc.location, "\n")] = 0;

    printf("Enter short description: ");
    fgets(inc.description, sizeof(inc.description), stdin);
    inc.description[strcspn(inc.description, "\n")] = 0;

    FILE *file = fopen(INCIDENTS_FILE, "a");
    if (!file) {
        printf("Error saving incident!\n");
        return;
    }

    fprintf(file, "%s | %s | %s | %s\n", inc.date, inc.type, inc.location, inc.description);
    fclose(file);

    setColor(10);
    printf("\nIncident logged successfully!\n");
    setColor(7);

    // Check for alerts
    int count = 0;
    FILE *read = fopen(INCIDENTS_FILE, "r");
    char line[256];
    while (fgets(line, sizeof(line), read)) {
        if (strstr(line, inc.location))
            count++;
    }
    fclose(read);

    if (count >= ALERT_THRESHOLD) {
        FILE *alert = fopen(ALERTS_FILE, "a");
        if (alert) {
            fprintf(alert, "[%s] ALERT: Too many incidents at %s (%d in total)\n",
                    inc.date, inc.location, count);
            fclose(alert);
        }
        setColor(12);
        printf("? ALERT: %d incidents recorded at %s! (See alerts.txt)\n", count, inc.location);
        setColor(7);
    }
}

// View all incidents
void viewIncidents() {
    system("cls");
    printHeader("Incident Log");

    FILE *file = fopen(INCIDENTS_FILE, "r");
    if (!file) {
        printf("No incidents recorded yet.\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);

    printf("\n-----------------------------------------------------\n");
}

// View active alerts
void viewAlerts() {
    system("cls");
    printHeader("Active Alerts");

    FILE *file = fopen(ALERTS_FILE, "r");
    if (!file) {
        printf("No alerts recorded.\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        setColor(12);
        printf("%s", line);
    }
    setColor(7);
    fclose(file);

    printf("\n-----------------------------------------------------\n");
}

// Show statistics by location (simple frequency counter)
void showStatistics() {
    system("cls");
    printHeader("Incident Statistics");

    FILE *file = fopen(INCIDENTS_FILE, "r");
    if (!file) {
        printf("No data available.\n");
        return;
    }

    char lines[500][256];
    char locations[100][50];
    int counts[100] = {0};
    int total = 0, unique = 0;

    while (fgets(lines[total], sizeof(lines[total]), file)) {
        char *token = strtok(lines[total], "|");
        token = strtok(NULL, "|");
        token = strtok(NULL, "|");
        if (token) {
            while (*token == ' ') token++;
            int found = 0;
            for (int i = 0; i < unique; i++) {
                if (strcmp(locations[i], token) == 0) {
                    counts[i]++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(locations[unique], token);
                counts[unique++] = 1;
            }
        }
        total++;
    }
    fclose(file);

    printf("Total incidents recorded: %d\n", total);
    printf("\nBy location:\n");
    for (int i = 0; i < unique; i++) {
        printf("  %-20s : %d\n", locations[i], counts[i]);
    }
}

// Generate a simple weekly summary
void generateSummary() {
    system("cls");
    printHeader("Weekly Summary Report");

    FILE *file = fopen(INCIDENTS_FILE, "r");
    if (!file) {
        printf("No incidents found.\n");
        return;
    }

    FILE *summary = fopen(SUMMARY_FILE, "w");
    if (!summary) {
        printf("Error creating summary file.\n");
        fclose(file);
        return;
    }

    fprintf(summary, "=== Weekly Summary Report ===\n");
    fprintf(summary, "Generated on: ");
    char now[30];
    getDate(now);
    fprintf(summary, "%s\n\n", now);

    char line[256];
    int total = 0;
    while (fgets(line, sizeof(line), file)) {
        fprintf(summary, "%s", line);
        total++;
    }

    fprintf(summary, "\nTotal incidents this week: %d\n", total);
    fclose(file);
    fclose(summary);

    printf("Summary generated successfully! (summary.txt)\n");
}

// Display main menu
void showMenu() {
    setColor(14);
    printf("\n=============================================\n");
    printf("      EMERGENCY RESPONSE LOGGER SYSTEM\n");
    printf("=============================================\n");
    setColor(7);
    printf("1. Log New Incident\n");
    printf("2. View All Incidents\n");
    printf("3. View Alerts\n");
    printf("4. Show Statistics\n");
    printf("5. Generate Weekly Summary\n");
    printf("6. Exit\n");
    printf("---------------------------------------------\n");
    printf("Enter your choice: ");
}

int main() {
    int choice;
    system("cls");

    while (1) {
        showMenu();
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1: logIncident(); break;
            case 2: viewIncidents(); break;
            case 3: viewAlerts(); break;
            case 4: showStatistics(); break;
            case 5: generateSummary(); break;
            case 6:
                setColor(10);
                printf("\nThank you for using Emergency Logger. Goodbye!\n");
                setColor(7);
                return 0;
            default:
                printf("\nInvalid choice. Try again.\n");
        }

        printf("\nPress ENTER to return to menu...");
        getchar();
        system("cls");
    }

    return 0;
}

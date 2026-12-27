
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define MAGENTA "\033[1;35m"
#define BOLD    "\033[1m"

#define MAX 200

// Function declarations

void addDonor(void);
void viewDonors(void);
void updateStock(void);
void checkAvailability(void);
void shortagePrediction(void);
void findNearest(void);
void checkAppointment(void);
void bookAppointment(void);
void viewAppointments(void);
void recordUsage(void);

// ---------------- INPUT FUNCTIONS ----------------

void readLine(char *str, int size)
{
    if (fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }

    str[strcspn(str, "\n")] = '\0';

    if (strchr(str, '\n') == NULL)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

int readInt(const char *message)
{
    char input[50];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);
        readLine(input, sizeof(input));

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (end != input && *end == '\0' &&
            value >= 0 && value <= 1000000)
            return (int)value;

        printf(RED "Invalid input! Enter a valid number.\n" RESET);
    }
}

int isValidMobile(const char *mobile)
{
    if (strlen(mobile) != 10)
        return 0;

    for (int i = 0; mobile[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)mobile[i]))
            return 0;
    }

    return 1;
}

int isValidBloodGroup(const char *bg)
{
    const char *groups[] =
    {
        "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
    };

    for (int i = 0; i < 8; i++)
    {
        if (strcmp(bg, groups[i]) == 0)
            return 1;
    }

    return 0;
}

// ---------------- STRUCTURES ----------------

typedef struct
{
    int id;
    char name[50];
    char blood_group[5];
    char city[30];
    char mobile[11];
} Donor;

typedef struct
{
    char hospital[50];
    char city[30];
    char blood_group[5];
    int units;
} Stock;

typedef struct
{
    char hospital[50];
    char city[30];
    int distance;
} Hospital;

// ---------------- LOGIN SYSTEM ----------------

int login(void)
{
    char username[30], password[30];
    int role;

    printf(RED "\n============================================\n" RESET);
    printf(BOLD GREEN "       EMERGENCY BLOOD & DONOR SYSTEM\n" RESET);
    printf(RED "============================================\n" RESET);

    printf("1. Doctor\n");
    printf("2. Leader (Blood Bank Manager)\n");
    printf("3. Finder (Foundation)\n");

    role = readInt("Select Role: ");

    printf(BLUE "Username: " RESET);
    readLine(username, sizeof(username));

    printf(BLUE "Password: " RESET);
    readLine(password, sizeof(password));

    if (role == 1 &&
        strcmp(username, "NINAD") == 0 &&
        strcmp(password, "NINAD123") == 0)
        return 1;

    if (role == 2 &&
        strcmp(username, "ALPESH") == 0 &&
        strcmp(password, "ALPESH123") == 0)
        return 2;

    if (role == 3 &&
        strcmp(username, "ASMITA") == 0 &&
        strcmp(password, "ASMITA123") == 0)
        return 3;

    printf(RED "\nInvalid Login!\n" RESET);
    return 0;
}

// ---------------- ADD DONOR ----------------

void addDonor(void)
{
    FILE *fp = fopen("donors.txt", "a");

    if (fp == NULL)
    {
        printf(RED "File Error!\n" RESET);
        return;
    }

    Donor d;

    d.id = readInt("Enter ID: ");

    printf("Enter Name: ");
    readLine(d.name, sizeof(d.name));

    printf("Enter Blood Group: ");
    readLine(d.blood_group, sizeof(d.blood_group));

    if (!isValidBloodGroup(d.blood_group))
    {
        printf(RED "Invalid Blood Group!\n" RESET);
        fclose(fp);
        return;
    }

    printf("Enter City: ");
    readLine(d.city, sizeof(d.city));

    printf("Enter Mobile (10 digits): ");
    readLine(d.mobile, sizeof(d.mobile));

    if (!isValidMobile(d.mobile))
    {
        printf(RED "Invalid Mobile Number!\n" RESET);
        fclose(fp);
        return;
    }

    fprintf(fp, "%d|%s|%s|%s|%s\n",
            d.id, d.name, d.blood_group, d.city, d.mobile);

    fclose(fp);

    printf(GREEN "\nDonor Added Successfully!\n" RESET);
}

// ---------------- VIEW DONORS ----------------

void viewDonors(void)
{
    FILE *fp = fopen("donors.txt", "r");

    if (fp == NULL)
    {
        printf(RED "\nNo Donor Records Found!\n" RESET);
        return;
    }

    char line[MAX];

    printf(GREEN "\n========== DONOR LIST ==========\n" RESET);

    int found = 0;

    while (fgets(line, sizeof(line), fp))
    {
        Donor d;

        char *token = strtok(line, "|");
        if (token == NULL) continue;
        d.id = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(d.name, sizeof(d.name), "%s", token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(d.blood_group, sizeof(d.blood_group), "%s", token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(d.city, sizeof(d.city), "%s", token);

        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        snprintf(d.mobile, sizeof(d.mobile), "%s", token);

        printf(YELLOW "\nID: %d\n" RESET, d.id);
        printf("Name: %s\n", d.name);
        printf("Blood Group: %s\n", d.blood_group);
        printf("City: %s\n", d.city);
        printf("Mobile: %s\n", d.mobile);
        printf(CYAN "------------------------------------\n" RESET);

        found = 1;
    }

    if (!found)
        printf("No Valid Donor Records!\n");

    fclose(fp);
}

// ---------------- UPDATE STOCK ----------------

void updateStock(void)
{
    FILE *fp = fopen("stock.txt", "a");

    if (fp == NULL)
    {
        printf(RED "File Error!\n" RESET);
        return;
    }

    Stock s;

    printf("Hospital Name: ");
    readLine(s.hospital, sizeof(s.hospital));

    printf("City: ");
    readLine(s.city, sizeof(s.city));

    printf("Blood Group: ");
    readLine(s.blood_group, sizeof(s.blood_group));

    if (!isValidBloodGroup(s.blood_group))
    {
        printf(RED "Invalid Blood Group!\n" RESET);
        fclose(fp);
        return;
    }

    s.units = readInt("Enter Units: ");

    fprintf(fp, "%s|%s|%s|%d\n",
            s.hospital, s.city, s.blood_group, s.units);

    fclose(fp);

    printf(GREEN "\nStock Updated Successfully!\n" RESET);
}

// ---------------- CHECK AVAILABILITY ----------------

void checkAvailability(void)
{
    FILE *fp = fopen("stock.txt", "r");

    if (fp == NULL)
    {
        printf(RED "No Stock Records Found!\n" RESET);
        return;
    }

    char bg[5];
    char line[MAX];

    printf("Enter Blood Group: ");
    readLine(bg, sizeof(bg));

    if (!isValidBloodGroup(bg))
    {
        printf(RED "Invalid Blood Group!\n" RESET);
        fclose(fp);
        return;
    }

    int found = 0;

    printf(GREEN "\n========== BLOOD AVAILABILITY ==========\n" RESET);

    while (fgets(line, sizeof(line), fp))
    {
        Stock s;

        char *token = strtok(line, "|");
        if (token == NULL) continue;
        snprintf(s.hospital, sizeof(s.hospital), "%s", token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(s.city, sizeof(s.city), "%s", token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(s.blood_group, sizeof(s.blood_group), "%s", token);

        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        s.units = atoi(token);

        if (strcmp(bg, s.blood_group) == 0)
        {
            found = 1;

            if (s.units > 0)
            {
                printf(GREEN "\nAvailable at: %s\n" RESET, s.hospital);
                printf("City: %s\n", s.city);
                printf("Blood Group: %s\n", s.blood_group);
                printf("Units: %d\n", s.units);
            }
            else
            {
                printf(RED "\nOut of Stock: %s (%s)\n" RESET,
                       s.hospital, s.city);
            }

            if (s.units < 5)
                printf(YELLOW "ALERT: Low Blood Stock!\n" RESET);
        }
    }

    if (!found)
        printf(RED "\nBlood Not Available!\n" RESET);

    fclose(fp);
}

// ---------------- FIND NEAREST HOSPITAL ----------------

void findNearest(void)
{
    FILE *fp = fopen("host.txt", "r");

    if (fp == NULL)
    {
        printf(RED "Hospital Data Not Found!\n" RESET);
        return;
    }

    Hospital h;
    char city[30], line[MAX];
    char nearest[50] = "";

    int min = 1000000;
    int found = 0;

    printf("Enter Your City: ");
    readLine(city, sizeof(city));

    while (fgets(line, sizeof(line), fp))
    {
        char *token = strtok(line, "|");
        if (token == NULL) continue;
        snprintf(h.hospital, sizeof(h.hospital), "%s", token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(h.city, sizeof(h.city), "%s", token);

        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        h.distance = atoi(token);

        if (h.distance >= 0 &&
            strcmp(city, h.city) == 0 &&
            h.distance < min)
        {
            min = h.distance;
            snprintf(nearest, sizeof(nearest), "%s", h.hospital);
            found = 1;
        }
    }

    if (found)
    {
        printf(GREEN "\nNearest Hospital: %s\n" RESET, nearest);
        printf("City: %s\n", city);
        printf("Distance: %d km\n", min);
    }
    else
    {
        printf(RED "No Hospital Found in This City!\n" RESET);
    }

    fclose(fp);
}

// ---------------- CHECK APPOINTMENT ----------------

void checkAppointment(void)
{
    printf(GREEN "\nDoctor Appointments Available: 10 AM - 4 PM\n" RESET);
}

// ---------------- BOOK APPOINTMENT ----------------

void bookAppointment(void)
{
    FILE *fp = fopen("appointments.txt", "a");

    if (fp == NULL)
    {
        printf(RED "File Error!\n" RESET);
        return;
    }

    char patient[50], hospital[50], date[20], time[10];

    printf("Enter Patient Name: ");
    readLine(patient, sizeof(patient));

    printf("Enter Hospital Name: ");
    readLine(hospital, sizeof(hospital));

    printf("Enter Date (DD-MM-YYYY): ");
    readLine(date, sizeof(date));

    printf("Enter Time (e.g. 11AM): ");
    readLine(time, sizeof(time));

    fprintf(fp, "%s|%s|%s|%s\n",
            patient, hospital, date, time);

    fclose(fp);

    printf(GREEN "\nAppointment Booked Successfully!\n" RESET);
}

// ---------------- VIEW APPOINTMENTS ----------------

void viewAppointments(void)
{
    FILE *fp = fopen("appointments.txt", "r");

    if (fp == NULL)
    {
        printf(RED "No Appointment Records Found!\n" RESET);
        return;
    }

    char line[MAX];
    int found = 0;

    printf(GREEN "\n========== APPOINTMENT LIST ==========\n" RESET);

    while (fgets(line, sizeof(line), fp))
    {
        char *patient = strtok(line, "|");
        char *hospital = strtok(NULL, "|");
        char *date = strtok(NULL, "|");
        char *time = strtok(NULL, "|\n");

        if (patient && hospital && date && time)
        {
            printf("\nPatient: %s\n", patient);
            printf("Hospital: %s\n", hospital);
            printf("Date: %s\n", date);
            printf("Time: %s\n", time);
            printf(CYAN "------------------------------------\n" RESET);

            found = 1;
        }
    }

    if (!found)
        printf("No Valid Appointment Records!\n");

    fclose(fp);
}

// ---------------- RECORD BLOOD USAGE ----------------

void recordUsage(void)
{
    FILE *fp = fopen("usage.txt", "a");

    if (fp == NULL)
    {
        printf(RED "File Error!\n" RESET);
        return;
    }

    char hospital[50], city[30], bg[5];
    int units;

    printf("Enter Hospital Name: ");
    readLine(hospital, sizeof(hospital));

    printf("Enter City: ");
    readLine(city, sizeof(city));

    printf("Enter Blood Group: ");
    readLine(bg, sizeof(bg));

    if (!isValidBloodGroup(bg))
    {
        printf(RED "Invalid Blood Group!\n" RESET);
        fclose(fp);
        return;
    }

    units = readInt("Enter Units Used (Monthly): ");

    fprintf(fp, "%s|%s|%s|%d\n",
            hospital, city, bg, units);

    fclose(fp);

    printf(GREEN "\nUsage Data Stored Successfully!\n" RESET);
}

// ---------------- SHORTAGE PREDICTION ----------------

void shortagePrediction(void)
{
    FILE *stockFile = fopen("stock.txt", "r");

    if (stockFile == NULL)
    {
        printf(RED "Stock File Not Found!\n" RESET);
        return;
    }

    FILE *usageFile = fopen("usage.txt", "r");

    if (usageFile == NULL)
    {
        printf(RED "Usage File Not Found!\n" RESET);
        fclose(stockFile);
        return;
    }

    char stockLine[MAX], usageLine[MAX];

    printf(MAGENTA "\n========== SHORTAGE PREDICTION REPORT ==========\n" RESET);

    int records = 0;

    while (fgets(stockLine, sizeof(stockLine), stockFile))
    {
        Stock s;

        char *token = strtok(stockLine, "|");
        if (token == NULL) continue;
        snprintf(s.hospital, sizeof(s.hospital), "%s", token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(s.city, sizeof(s.city), "%s", token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        snprintf(s.blood_group, sizeof(s.blood_group), "%s", token);

        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        s.units = atoi(token);

        int totalUsed = 0;

        rewind(usageFile);

        while (fgets(usageLine, sizeof(usageLine), usageFile))
        {
            char hospital[50], city[30], bg[5];
            int used;

            token = strtok(usageLine, "|");
            if (token == NULL) continue;
            snprintf(hospital, sizeof(hospital), "%s", token);

            token = strtok(NULL, "|");
            if (token == NULL) continue;
            snprintf(city, sizeof(city), "%s", token);

            token = strtok(NULL, "|");
            if (token == NULL) continue;
            snprintf(bg, sizeof(bg), "%s", token);

            token = strtok(NULL, "|\n");
            if (token == NULL) continue;
            used = atoi(token);

            if (strcmp(s.hospital, hospital) == 0 &&
                strcmp(s.city, city) == 0 &&
                strcmp(s.blood_group, bg) == 0)
            {
                totalUsed += used;
            }
        }

        printf(YELLOW "\nHospital: %s\n" RESET, s.hospital);
        printf("City: %s\n", s.city);
        printf("Blood Group: %s\n", s.blood_group);
        printf("Current Stock: %d units\n", s.units);

        if (totalUsed <= 0)
        {
            printf("No usage data available.\n");
            continue;
        }

        float avgUsage = totalUsed / 30.0f;

        float daysLeft = (float)s.units / avgUsage;

        printf("Monthly Usage: %d units\n", totalUsed);
        printf("Average Daily Usage: %.2f units\n", avgUsage);
        printf("Estimated Days Left: %.2f days\n", daysLeft);

        if (daysLeft < 3)
        {
            printf(RED "CRITICAL SHORTAGE!\n" RESET);
        }
        else if (daysLeft < 7)
        {
            printf(YELLOW "WARNING: Stock Running Low!\n" RESET);
        }
        else
        {
            printf(GREEN "Stock Status: SAFE\n" RESET);
        }

        records++;
    }

    if (records == 0)
        printf("No Stock Records Available!\n");

    fclose(stockFile);
    fclose(usageFile);
}

// ---------------- MAIN FUNCTION ----------------

int main(void)
{
    int role;

    while (1)
    {
        role = login();

        if (role == 0)
        {
            printf("Please Try Again!\n");
            continue;
        }

        // ---------------- DOCTOR MENU ----------------

        if (role == 1)
        {
            int ch;

            do
            {
                printf(MAGENTA "\n========== DOCTOR MENU ==========\n" RESET);
                printf("1. Check Availability\n");
                printf("2. Find Nearest Hospital\n");
                printf("3. Book Appointment\n");
                printf("4. View Appointment\n");
                printf("5. Check Appointment\n");
                printf("6. Logout\n");
                printf("0. Exit Program\n");

                ch = readInt("Enter Choice: ");

                switch (ch)
                {
                    case 1:
                        checkAvailability();
                        break;

                    case 2:
                        findNearest();
                        break;

                    case 3:
                        bookAppointment();
                        break;

                    case 4:
                        viewAppointments();
                        break;

                    case 5:
                        checkAppointment();
                        break;

                    case 6:
                        printf(GREEN "Doctor Logged Out!\n" RESET);
                        break;

                    case 0:
                        printf("Exiting Program...\n");
                        exit(0);

                    default:
                        printf(RED "Invalid Choice!\n" RESET);
                }

            } while (ch != 6);
        }

        // ---------------- LEADER MENU ----------------

        else if (role == 2)
        {
            int ch;

            do
            {
                printf(MAGENTA "\n========== LEADER MENU ==========\n" RESET);
                printf("1. Add Donor\n");
                printf("2. View Donor\n");
                printf("3. Update Stock\n");
                printf("4. Record Blood Usage\n");
                printf("5. Logout\n");
                printf("0. Exit Program\n");

                ch = readInt("Enter Choice: ");

                switch (ch)
                {
                    case 1:
                        addDonor();
                        break;

                    case 2:
                        viewDonors();
                        break;

                    case 3:
                        updateStock();
                        break;

                    case 4:
                        recordUsage();
                        break;

                    case 5:
                        printf(GREEN "Leader Logged Out!\n" RESET);
                        break;

                    case 0:
                        printf("Exiting Program...\n");
                        exit(0);

                    default:
                        printf(RED "Invalid Choice!\n" RESET);
                }

            } while (ch != 5);
        }

        // ---------------- FINDER MENU ----------------

        else if (role == 3)
        {
            int ch;

            do
            {
                printf(MAGENTA "\n========== FINDER MENU ==========\n" RESET);
                printf("1. Check Blood Stock\n");
                printf("2. Shortage Report\n");
                printf("3. Find Nearest Hospital\n");
                printf("4. Logout\n");
                printf("0. Exit Program\n");

                ch = readInt("Enter Choice: ");

                switch (ch)
                {
                    case 1:
                        checkAvailability();
                        break;

                    case 2:
                        shortagePrediction();
                        break;

                    case 3:
                        findNearest();
                        break;

                    case 4:
                        printf(GREEN "Finder Logged Out!\n" RESET);
                        break;

                    case 0:
                        printf("Exiting Program...\n");
                        exit(0);

                    default:
                        printf(RED "Invalid Choice!\n" RESET);
                }

            } while (ch != 4);
        }
    }

    return 0;
}

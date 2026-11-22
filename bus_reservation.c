/*
 * Project  : Bus Ticket Booking System (Project 20)
 * Subject  : C Programming
 * Topics   : Structures, Arrays, File Handling
 * Name     : ____________
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUS_FILE "buses.dat"
#define TICKET_FILE "bookings.dat"
#define MAX_BUS 20
#define TOTAL_SEATS 30       /* 10 rows, 2 + 1 seating */
#define SINGLE_EXTRA 50      /* extra fare for single seats (right side) */
#define FIRST_TICKET 1001

typedef struct
{
    int busNo;
    char type[20];
    char source[20];
    char destination[20];
    char date[12];
    char time[8];
    int fare;
    int seat[TOTAL_SEATS + 1];    /* seat[1] to seat[30], 0 = empty, 1 = booked */
} Bus;

typedef struct
{
    int ticketNo;
    int busNo;
    int seatNo;
    char name[30];
    int age;
    char gender;
    char phone[15];
    int fare;
    char status;      /* 'B' = booked, 'C' = cancelled */
} Ticket;

Bus buses[MAX_BUS];
int busCount = 0;


/* ---------------- bus file functions ---------------- */

void save_buses()
{
    FILE *fp;
    fp = fopen(BUS_FILE, "wb");
    if (fp == NULL)
    {
        printf("Error saving buses!\n");
        return;
    }
    fwrite(&busCount, sizeof(int), 1, fp);         /* first how many buses */
    fwrite(buses, sizeof(Bus), busCount, fp);      /* then the whole array */
    fclose(fp);
}

/* buses that are there when program runs first time */
void default_buses()
{
    Bus b[5] =
    {
        {101, "AC Seater", "Delhi", "Haridwar", "24-12-2026", "06:00", 550, {0}},
        {102, "AC Sleeper", "Delhi", "Manali", "24-12-2026", "19:30", 1350, {0}},
        {103, "Non AC", "Chandigarh", "Amritsar", "25-12-2026", "08:15", 320, {0}},
        {104, "AC Seater", "Jaipur", "Udaipur", "26-12-2026", "22:00", 780, {0}},
        {105, "AC Sleeper", "Delhi", "Lucknow", "27-12-2026", "21:45", 1100, {0}}
    };
    int i;

    for (i = 0; i < 5; i++)
        buses[i] = b[i];
    busCount = 5;
}

void load_buses()
{
    FILE *fp;
    fp = fopen(BUS_FILE, "rb");
    if (fp == NULL)
    {
        /* file not there, so running first time */
        default_buses();
        save_buses();
        return;
    }
    if (fread(&busCount, sizeof(int), 1, fp) != 1 || busCount > MAX_BUS)
        busCount = 0;
    fread(buses, sizeof(Bus), busCount, fp);
    fclose(fp);
}

int find_bus(int no)
{
    int i;
    for (i = 0; i < busCount; i++)
    {
        if (buses[i].busNo == no)
            return i;
    }
    return -1;
}

int free_seats(int i)
{
    int s, count = 0;
    for (s = 1; s <= TOTAL_SEATS; s++)
    {
        if (buses[i].seat[s] == 0)
            count++;
    }
    return count;
}

void show_buses()
{
    int i;
    printf("\n%-6s %-18s %-12s %-11s %-11s %-6s %-6s %s\n", "Bus", "Type", "From", "To", "Date", "Time", "Fare", "Seats Left");
    printf("-------------------------------------------------------------------------------------------\n");
    for (i = 0; i < busCount; i++)
    {
        printf("%-6d %-18s %-12s %-11s %-11s %-6s %-6d %d\n", buses[i].busNo, buses[i].type, buses[i].source,
               buses[i].destination, buses[i].date, buses[i].time, buses[i].fare, free_seats(i));
    }
}

void show_layout(int i)
{
    int s;

    printf("\nBus %d | %s to %s | %s %s\n", buses[i].busNo, buses[i].source, buses[i].destination, buses[i].date, buses[i].time);
    printf("\n   ---------- FRONT ----------\n");
    printf("                    [Driver]\n\n");
    printf("   ");
    for (s = 1; s <= TOTAL_SEATS; s++)
    {
        if (buses[i].seat[s] == 1)
            printf("[XX ]");
        else if (s <= 3)
            printf("[%2dL]", s);    /* first row is for ladies */
        else
            printf("[%2d ]", s);

        if (s % 3 == 2)
            printf("        ");     /* aisle */
        if (s % 3 == 0 && s != TOTAL_SEATS)
            printf("\n   ");
    }
    printf("\n\n   XX = booked   L = ladies seat\n");
    printf("   Right side seats are single seats (+Rs %d)\n", SINGLE_EXTRA);
    printf("   Seats left: %d/%d\n", free_seats(i), TOTAL_SEATS);
}


/* ---------------- ticket file functions ---------------- */

/* number of tickets = size of file / size of one ticket */
int ticket_count()
{
    FILE *fp;
    long size;

    fp = fopen(TICKET_FILE, "rb");
    if (fp == NULL)
        return 0;
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fclose(fp);
    return size / sizeof(Ticket);
}

/* ticket 1001 is record 0, 1002 is record 1 and so on,
   so we can directly jump to the record using fseek */
int read_ticket(int no, Ticket *t)
{
    FILE *fp;

    if (no < FIRST_TICKET || no >= FIRST_TICKET + ticket_count())
        return 0;

    fp = fopen(TICKET_FILE, "rb");
    if (fp == NULL)
        return 0;
    fseek(fp, (long)(no - FIRST_TICKET) * sizeof(Ticket), SEEK_SET);
    fread(t, sizeof(Ticket), 1, fp);
    fclose(fp);
    return 1;
}

void print_ticket(Ticket t)
{
    int i = find_bus(t.busNo);

    printf("\n+------------------------------------------+\n");
    printf("  TICKET NO  : %d\n", t.ticketNo);
    if (t.status == 'B')
        printf("  STATUS     : BOOKED\n");
    else
        printf("  STATUS     : CANCELLED\n");
    printf("  BUS        : %d (%s)\n", t.busNo, buses[i].type);
    printf("  ROUTE      : %s -> %s\n", buses[i].source, buses[i].destination);
    printf("  DATE/TIME  : %s, %s\n", buses[i].date, buses[i].time);
    printf("  PASSENGER  : %s (%d, %c)\n", t.name, t.age, t.gender);
    printf("  MOBILE     : %s\n", t.phone);
    printf("  SEAT NO    : %d\n", t.seatNo);
    printf("  FARE       : Rs %d\n", t.fare);
    printf("+------------------------------------------+\n");
}

int valid_phone(char p[])
{
    int i;
    if (strlen(p) != 10)
        return 0;
    for (i = 0; i < 10; i++)
    {
        if (p[i] < '0' || p[i] > '9')
            return 0;
    }
    return 1;
}


/* ---------------- main menu options ---------------- */

void seat_layout()
{
    int no = 0, i;
    show_buses();
    printf("\nEnter bus number: ");
    scanf("%d", &no);
    i = find_bus(no);
    if (i == -1)
    {
        printf("Bus not found!\n");
        return;
    }
    show_layout(i);
}

void book_ticket()
{
    Ticket t = {0};
    FILE *fp;
    int no = 0, i;
    char ch;

    show_buses();
    printf("\nEnter bus number: ");
    scanf("%d", &no);
    i = find_bus(no);
    if (i == -1)
    {
        printf("Bus not found!\n");
        return;
    }
    if (free_seats(i) == 0)
    {
        printf("Sorry, this bus is full!\n");
        return;
    }

    printf("\nPassenger name: ");
    scanf(" %29[^\n]", t.name);

    printf("Age: ");
    scanf("%d", &t.age);
    if (t.age < 1 || t.age > 110)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Gender (M/F/O): ");
    scanf(" %c", &t.gender);
    if (t.gender >= 'a' && t.gender <= 'z')
        t.gender = t.gender - 32;
    if (t.gender != 'M' && t.gender != 'F' && t.gender != 'O')
    {
        printf("Invalid gender!\n");
        return;
    }

    printf("Mobile number: ");
    scanf("%14s", t.phone);
    if (valid_phone(t.phone) == 0)
    {
        printf("Mobile number must be 10 digits!\n");
        return;
    }

    show_layout(i);

    /* ask again and again until a correct seat is chosen */
    while (1)
    {
        printf("\nEnter seat number (0 to go back): ");
        if (scanf("%d", &t.seatNo) != 1 || t.seatNo == 0)
            return;

        if (t.seatNo < 1 || t.seatNo > TOTAL_SEATS)
            printf("Seat number should be from 1 to %d\n", TOTAL_SEATS);
        else if (buses[i].seat[t.seatNo] == 1)
            printf("Seat %d is already booked!\n", t.seatNo);
        else if (t.seatNo <= 3 && t.gender != 'F')
            printf("Seats 1 to 3 are reserved for ladies!\n");
        else
            break;
    }

    t.fare = buses[i].fare;
    if (t.seatNo % 3 == 0)
        t.fare = t.fare + SINGLE_EXTRA;     /* single seat */

    printf("\nFare: Rs %d", t.fare);
    if (t.seatNo % 3 == 0)
        printf(" (includes Rs %d for single seat)", SINGLE_EXTRA);
    printf("\nConfirm booking? (y/n): ");
    scanf(" %c", &ch);
    if (ch != 'y' && ch != 'Y')
    {
        printf("Booking not done.\n");
        return;
    }

    t.ticketNo = FIRST_TICKET + ticket_count();
    t.busNo = no;
    t.status = 'B';

    fp = fopen(TICKET_FILE, "ab");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&t, sizeof(Ticket), 1, fp);
    fclose(fp);

    buses[i].seat[t.seatNo] = 1;     /* mark seat booked and save bus file */
    save_buses();

    printf("\nTicket booked successfully!");
    print_ticket(t);
}

void cancel_ticket()
{
    FILE *fp;
    Ticket t;
    int no = 0, i, refund;
    char ch;

    printf("\nEnter ticket number: ");
    scanf("%d", &no);
    if (read_ticket(no, &t) == 0)
    {
        printf("Invalid ticket number!\n");
        return;
    }
    if (t.status == 'C')
    {
        printf("This ticket is already cancelled.\n");
        return;
    }

    print_ticket(t);
    printf("Cancel this ticket? (y/n): ");
    scanf(" %c", &ch);
    if (ch != 'y' && ch != 'Y')
    {
        printf("Ticket not cancelled.\n");
        return;
    }

    /* record is not deleted, only status is changed to C */
    t.status = 'C';
    fp = fopen(TICKET_FILE, "rb+");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }
    fseek(fp, (long)(no - FIRST_TICKET) * sizeof(Ticket), SEEK_SET);
    fwrite(&t, sizeof(Ticket), 1, fp);
    fclose(fp);

    /* seat becomes empty again */
    i = find_bus(t.busNo);
    buses[i].seat[t.seatNo] = 0;
    save_buses();

    refund = t.fare - (t.fare * 25) / 100;
    printf("\nTicket cancelled.\n");
    printf("Refund amount: Rs %d (25%% deducted)\n", refund);
}

void view_ticket()
{
    Ticket t;
    int no = 0;

    printf("\nEnter ticket number: ");
    scanf("%d", &no);
    if (read_ticket(no, &t) == 0)
        printf("Invalid ticket number!\n");
    else
        print_ticket(t);
}

/* copies string into out[] in small letters */
void to_lower(char s[], char out[])
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
            out[i] = s[i] + 32;
        else
            out[i] = s[i];
    }
    out[i] = '\0';
}

void search_name()
{
    FILE *fp;
    Ticket t;
    char key[30], keySmall[30], nameSmall[30], route[45];
    int i, found = 0;

    printf("\nEnter passenger name (full or part): ");
    scanf(" %29[^\n]", key);
    to_lower(key, keySmall);

    fp = fopen(TICKET_FILE, "rb");
    if (fp == NULL)
    {
        printf("No bookings yet!\n");
        return;
    }

    printf("\n%-7s %-20s %-5s %-5s %-22s %-11s %s\n", "Ticket", "Name", "Bus", "Seat", "Route", "Date", "Status");
    printf("-----------------------------------------------------------------------------------\n");
    while (fread(&t, sizeof(Ticket), 1, fp) == 1)
    {
        to_lower(t.name, nameSmall);
        if (strstr(nameSmall, keySmall) != NULL)
        {
            i = find_bus(t.busNo);
            sprintf(route, "%s-%s", buses[i].source, buses[i].destination);
            printf("%-7d %-20s %-5d %-5d %-22s %-11s %s\n", t.ticketNo, t.name, t.busNo, t.seatNo, route,
                   buses[i].date, (t.status == 'B') ? "Booked" : "Cancelled");
            found++;
        }
    }
    fclose(fp);

    if (found == 0)
        printf("No passenger found with this name.\n");
}


/* ---------------- admin options ---------------- */

void add_bus()
{
    Bus b;
    int i;

    if (busCount >= MAX_BUS)
    {
        printf("Cannot add more buses!\n");
        return;
    }

    printf("\nBus number: ");
    b.busNo = 0;
    scanf("%d", &b.busNo);
    if (b.busNo <= 0 || find_bus(b.busNo) != -1)
    {
        printf("Invalid bus number or bus already exists!\n");
        return;
    }
    printf("Bus type (eg. AC Sleeper): ");
    scanf(" %19[^\n]", b.type);
    printf("From: ");
    scanf(" %19[^\n]", b.source);
    printf("To: ");
    scanf(" %19[^\n]", b.destination);
    printf("Date (dd-mm-yyyy): ");
    scanf("%11s", b.date);
    if (strlen(b.date) != 10 || b.date[2] != '-' || b.date[5] != '-')
    {
        printf("Date format is wrong!\n");
        return;
    }
    printf("Departure time (hh:mm): ");
    scanf("%7s", b.time);
    printf("Fare: ");
    b.fare = 0;
    scanf("%d", &b.fare);
    if (b.fare <= 0)
    {
        printf("Invalid fare!\n");
        return;
    }

    for (i = 0; i <= TOTAL_SEATS; i++)
        b.seat[i] = 0;          /* new bus, all seats empty */

    buses[busCount] = b;
    busCount++;
    save_buses();
    printf("Bus %d added!\n", b.busNo);
}

void passenger_list()
{
    FILE *fp;
    Ticket t, temp, list[TOTAL_SEATS];
    int no = 0, idx, i, j, n = 0, total = 0;

    printf("\nEnter bus number: ");
    scanf("%d", &no);
    idx = find_bus(no);
    if (idx == -1)
    {
        printf("Bus not found!\n");
        return;
    }

    fp = fopen(TICKET_FILE, "rb");
    if (fp != NULL)
    {
        while (fread(&t, sizeof(Ticket), 1, fp) == 1)
        {
            if (t.busNo == no && t.status == 'B' && n < TOTAL_SEATS)
            {
                list[n] = t;
                n++;
            }
        }
        fclose(fp);
    }

    /* bubble sort by seat number */
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (list[j].seatNo > list[j + 1].seatNo)
            {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("\nPASSENGER LIST - Bus %d (%s to %s, %s)\n", no, buses[idx].source, buses[idx].destination, buses[idx].date);
    printf("%-5s %-20s %-4s %-4s %-12s %s\n", "Seat", "Name", "Age", "Sex", "Mobile", "Ticket");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
    {
        printf("%-5d %-20s %-4d %-4c %-12s %d\n", list[i].seatNo, list[i].name, list[i].age, list[i].gender,
               list[i].phone, list[i].ticketNo);
        total = total + list[i].fare;
    }
    if (n == 0)
        printf("No passengers booked yet.\n");
    printf("------------------------------------------------------------\n");
    printf("Seats booked: %d/%d   Collection: Rs %d\n", n, TOTAL_SEATS, total);
}

void all_bookings()
{
    FILE *fp;
    Ticket t;
    int booked = 0, cancelled = 0, total = 0;

    fp = fopen(TICKET_FILE, "rb");
    if (fp == NULL)
    {
        printf("\nNo bookings yet!\n");
        return;
    }

    printf("\n%-7s %-20s %-5s %-5s %-12s %-6s %s\n", "Ticket", "Name", "Bus", "Seat", "Mobile", "Fare", "Status");
    printf("---------------------------------------------------------------------\n");
    while (fread(&t, sizeof(Ticket), 1, fp) == 1)
    {
        printf("%-7d %-20s %-5d %-5d %-12s %-6d ", t.ticketNo, t.name, t.busNo, t.seatNo, t.phone, t.fare);
        if (t.status == 'B')
        {
            printf("Booked\n");
            booked++;
            total = total + t.fare;
        }
        else
        {
            printf("Cancelled\n");
            cancelled++;
        }
    }
    fclose(fp);

    printf("---------------------------------------------------------------------\n");
    printf("Booked: %d   Cancelled: %d   Collection: Rs %d\n", booked, cancelled, total);
}

void admin_panel()
{
    char pass[20], ch = ' ';

    printf("\nEnter admin password: ");
    scanf("%19s", pass);
    if (strcmp(pass, "admin123") != 0)
    {
        printf("Wrong password!\n");
        return;
    }

    do
    {
        printf("\n------- ADMIN PANEL -------\n");
        printf("a. Add New Bus\n");
        printf("b. Passenger List of a Bus\n");
        printf("c. All Bookings\n");
        printf("x. Back\n");
        printf("Enter option: ");
        if (scanf(" %c", &ch) != 1)
            return;

        switch (ch)
        {
        case 'a':
            add_bus();
            break;
        case 'b':
            passenger_list();
            break;
        case 'c':
            all_bookings();
            break;
        case 'x':
            break;
        default:
            printf("Wrong option!\n");
        }
    } while (ch != 'x');
}

int main()
{
    char choice = ' ';

    load_buses();

    do
    {
        printf("\n\n=============================================\n");
        printf("         BUS TICKET BOOKING SYSTEM\n");
        printf("=============================================\n");
        printf("1. Show Buses\n");
        printf("2. Seat Layout\n");
        printf("3. Book Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. View Ticket\n");
        printf("6. Search Passenger by Name\n");
        printf("7. Admin Panel\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if (scanf(" %c", &choice) != 1)
            break;

        switch (choice)
        {
        case '1':
            show_buses();
            break;
        case '2':
            seat_layout();
            break;
        case '3':
            book_ticket();
            break;
        case '4':
            cancel_ticket();
            break;
        case '5':
            view_ticket();
            break;
        case '6':
            search_name();
            break;
        case '7':
            admin_panel();
            break;
        case '0':
            printf("\nThank you! Have a safe journey.\n");
            break;
        default:
            printf("\nWrong choice!\n");
        }
    } while (choice != '0');

    return 0;
}

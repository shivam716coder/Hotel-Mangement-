#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 20

struct Customer
{
    int roomNumber;
    char name[50];
    char phone[20];
    int days;
    float bill;
    int booked;
};

struct Customer rooms[MAX_ROOMS];

/* Function to initialize rooms */
void initializeRooms()
{
    int i;

    for (i = 0; i < MAX_ROOMS; i++)
    {
        rooms[i].roomNumber = i + 1;
        rooms[i].booked = 0;
        rooms[i].days = 0;
        rooms[i].bill = 0;
    }
}

/* Display all rooms */
void displayRooms()
{
    int i;

    printf("\n====================================\n");
    printf("          HOTEL ROOM STATUS\n");
    printf("====================================\n");

    for (i = 0; i < MAX_ROOMS; i++)
    {
        printf("Room %2d : ", rooms[i].roomNumber);

        if (rooms[i].booked == 1)
            printf("BOOKED\n");
        else
            printf("AVAILABLE\n");
    }
}

/* Book a room */
void bookRoom()
{
    int room;
    float pricePerDay = 1500;

    printf("\nEnter room number (1-%d): ", MAX_ROOMS);
    scanf("%d", &room);

    if (room < 1 || room > MAX_ROOMS)
    {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[room - 1].booked == 1)
    {
        printf("Sorry! Room %d is already booked.\n", room);
        return;
    }

    printf("Enter customer name: ");
    scanf(" %[^\n]", rooms[room - 1].name);

    printf("Enter phone number: ");
    scanf("%s", rooms[room - 1].phone);

    printf("Enter number of days: ");
    scanf("%d", &rooms[room - 1].days);

    if (rooms[room - 1].days <= 0)
    {
        printf("Invalid number of days!\n");
        return;
    }

    rooms[room - 1].roomNumber = room;
    rooms[room - 1].bill =
        rooms[room - 1].days * pricePerDay;

    rooms[room - 1].booked = 1;

    printf("\n====================================\n");
    printf("       ROOM BOOKED SUCCESSFULLY\n");
    printf("====================================\n");

    printf("Customer Name : %s\n", rooms[room - 1].name);
    printf("Room Number   : %d\n", room);
    printf("Days          : %d\n", rooms[room - 1].days);
    printf("Total Bill    : Rs. %.2f\n",
           rooms[room - 1].bill);
}

/* Display customer details */
void customerDetails()
{
    int room;

    printf("\nEnter room number: ");
    scanf("%d", &room);

    if (room < 1 || room > MAX_ROOMS)
    {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[room - 1].booked == 0)
    {
        printf("Room %d is not booked.\n", room);
        return;
    }

    printf("\n====================================\n");
    printf("          CUSTOMER DETAILS\n");
    printf("====================================\n");

    printf("Customer Name : %s\n", rooms[room - 1].name);
    printf("Phone Number  : %s\n", rooms[room - 1].phone);
    printf("Room Number   : %d\n", rooms[room - 1].roomNumber);
    printf("Days Stayed   : %d\n", rooms[room - 1].days);
    printf("Total Bill    : Rs. %.2f\n",
           rooms[room - 1].bill);
}

/* Cancel booking */
void cancelBooking()
{
    int room;

    printf("\nEnter room number to cancel: ");
    scanf("%d", &room);

    if (room < 1 || room > MAX_ROOMS)
    {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[room - 1].booked == 0)
    {
        printf("Room %d is not booked.\n", room);
        return;
    }

    rooms[room - 1].booked = 0;
    rooms[room - 1].days = 0;
    rooms[room - 1].bill = 0;

    strcpy(rooms[room - 1].name, "");
    strcpy(rooms[room - 1].phone, "");

    printf("Booking for Room %d cancelled successfully!\n", room);
}

/* Display all booked customers */
void allCustomers()
{
    int i;
    int found = 0;

    printf("\n====================================\n");
    printf("       ALL BOOKED CUSTOMERS\n");
    printf("====================================\n");

    for (i = 0; i < MAX_ROOMS; i++)
    {
        if (rooms[i].booked == 1)
        {
            found = 1;

            printf("\nRoom Number : %d\n",
                   rooms[i].roomNumber);

            printf("Name        : %s\n",
                   rooms[i].name);

            printf("Phone       : %s\n",
                   rooms[i].phone);

            printf("Days        : %d\n",
                   rooms[i].days);

            printf("Bill        : Rs. %.2f\n",
                   rooms[i].bill);

            printf("------------------------------------\n");
        }
    }

    if (found == 0)
    {
        printf("No rooms are currently booked.\n");
    }
}

/* Main function */
int main()
{
    int choice;

    initializeRooms();

    while (1)
    {
        printf("\n\n");
        printf("====================================\n");
        printf("       WELCOME TO HOTEL MANAGEMENT\n");
        printf("====================================\n");

        printf("1. Display Room Status\n");
        printf("2. Book a Room\n");
        printf("3. Customer Details\n");
        printf("4. Display All Customers\n");
        printf("5. Cancel Booking\n");
        printf("6. Exit\n");

        printf("====================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                displayRooms();
                break;

            case 2:
                bookRoom();
                break;

            case 3:
                customerDetails();
                break;

            case 4:
                allCustomers();
                break;

            case 5:
                cancelBooking();
                break            case 6:
                printf("\nThank you for using Hotel Management System!\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRANSFERREQUEST "Transfer_listing.txt"
#define LANDLORDBOOK "landlordbook.txt"
#define NAMEDATAFILE "namedata.txt"
#define FILENAME "user_input.txt"
#define UPTENANTNAME "Tenant_displayDATA.txt"
#define MAX_DATA_LENGTH 100
#define NUM_ROOMS 20
#define MAX_TENANTS 5
#define NUM_MONTH 12
#define MAX_NAME_LENGTH 100
#define HEADER "Room Name\t Room Price\t Num of Occupants\t Vacant\n"

// Months array for payment status
const char *months[NUM_MONTH] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

// Structure to represent a room in the boardi1ng house
typedef struct {
    char name[MAX_DATA_LENGTH];
    float price;
    int num_tenants;
    int num_vacant;
    char tenants[MAX_TENANTS][MAX_DATA_LENGTH];
} BoardingHouseRoom;
typedef struct {
    char room_name[MAX_DATA_LENGTH];
    char tenant_name[MAX_NAME_LENGTH];
    char date[MAX_DATA_LENGTH];
} BookingRequest;
typedef struct {
    char Tname[MAX_NAME_LENGTH];   // Tenant name
    char Rname[MAX_NAME_LENGTH];   // Room name
    char Date[MAX_DATA_LENGTH];   // Date of entry
    float ToPaid;                  // Total paid
    float ToBalance;               // Total balance
    char monthStats[NUM_MONTH][MAX_DATA_LENGTH]; // Payment status for each month
} TenantData;

// Converts a month name to its corresponding numeric representation ("April" to "04")
const char* convert_month_to_number(const char* month_name) {
    if (strcasecmp(month_name, "January") == 0) return "01";
    if (strcasecmp(month_name, "February") == 0) return "02";
    if (strcasecmp(month_name, "March") == 0) return "03";
    if (strcasecmp(month_name, "April") == 0) return "04";
    if (strcasecmp(month_name, "May") == 0) return "05";
    if (strcasecmp(month_name, "June") == 0) return "06";
    if (strcasecmp(month_name, "July") == 0) return "07";
    if (strcasecmp(month_name, "August") == 0) return "08";
    if (strcasecmp(month_name, "September") == 0) return "09";
    if (strcasecmp(month_name, "October") == 0) return "10";
    if (strcasecmp(month_name, "November") == 0) return "11";
    if (strcasecmp(month_name, "December") == 0) return "12";

    return NULL;  // Return NULL if the month name is invalid
}

int create_missing_files();
int passfor_landlord();
int landlord_workplace();
int Roomediting();
int tenantlistbooking();
int tenant_booking();
int OverAll_Management();
int Tenant_OverAllmanagement();
int Room_management();
void load_Onlyrooms();
int tenant_manage();

//clearing the console 
int new_line(){
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}
int display_existing_bookings() {
    FILE *file = fopen(LANDLORDBOOK, "r");
    if (file == NULL) {
        printf("Error opening booking file: %s\n", LANDLORDBOOK);
        return 1;  // Error opening file
    }

    BookingRequest bookings[100];  // Array to hold booking data
    int booking_count = 0;  // Counter for number of bookings

    // Read existing bookings from the file
    while (fscanf(file, "%99s %99s %99s", bookings[booking_count].room_name, 
                  bookings[booking_count].tenant_name, 
                  bookings[booking_count].date) != EOF && booking_count < 100) {
        booking_count++;
    }

    fclose(file);  // Close the file

    if (booking_count == 0) {
        printf("No existing bookings found.\n");
        return 0;  // No bookings to display
    }

    printf("Existing Bookings:\n");
    for (int i = 0; i < booking_count; i++) {
        printf("Room: %s, Tenant: %s, Date: %s\n", bookings[i].room_name, bookings[i].tenant_name, bookings[i].date);
    }

    return 0;  // Success
}

void load_rooms(BoardingHouseRoom rooms[]) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", FILENAME);
        return;
    }
    for (int i = 0; i < NUM_ROOMS; i++) {
        fscanf(file, "%s %f %d %d", rooms[i].name, &rooms[i].price, &rooms[i].num_tenants, &rooms[i].num_vacant);
        for (int j = 0; j < rooms[i].num_tenants; j++) {
            fscanf(file, "%s", rooms[i].tenants[j]);
        }
    }
    fclose(file);
}

// Function to load room data from a file
int Starting_load_rooms(BoardingHouseRoom rooms[], int *room_count) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", FILENAME);
        *room_count = 0;  // Safety: Set room count to 0 if file can't be opened
        return 1;  // Indicates error
    }

    int count = 0;
    while (fscanf(file, "%99s %f %d %d", rooms[count].name, &rooms[count].price,
                  &rooms[count].num_tenants, &rooms[count].num_vacant) != EOF && count < NUM_ROOMS) {
        for (int i = 0; i < rooms[count].num_tenants && i < MAX_TENANTS; i++) {
            fscanf(file, "%99s", rooms[count].tenants[i]);
        }
        count++;
    }
    *room_count = count;

    fclose(file);

    return 0;  // Success
}

int display_rooms(const BoardingHouseRoom rooms[], int room_count) {

    new_line();
    printf("_________________________OVER ALL ROOM DATA_______________________________\n");
    if (room_count == 0) {
        printf("No room information available.\n");
        return 1;  // Indicates error
    }
    // Display the room information
      int displayed_rooms = 0;

    // Display room information for rooms with price greater than 0
    for (int i = 0; i < room_count; i++) {
        if (rooms[i].price > 0) {  // Only display rooms with a positive price
            printf("Room %d - Name: %s, Price: %.2f, Vacant Spaces: %d, Number of tenants: %d\n",
                   i + 1, rooms[i].name, rooms[i].price, rooms[i].num_vacant, rooms[i].num_tenants);

            for (int j = 0; j < rooms[i].num_tenants; j++) {
                printf("  Tenant %d: %s\n", j + 1, rooms[i].tenants[j]);
            }

            displayed_rooms++;  // Keep track of how many rooms were displayed
        }
    }

    if (displayed_rooms == 0) {
        printf("No rooms with a price greater than 0 found.\n");
    }

    return 0;  // Success
}

void save_rooms(BoardingHouseRoom rooms[]) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }
    for (int i = 0; i < NUM_ROOMS; ++i) {
        fprintf(file, "%s %.2f %d %d\n", rooms[i].name, rooms[i].price, rooms[i].num_tenants, rooms[i].num_vacant);
        for (int j = 0; j < rooms[i].num_tenants; ++j) {
            fprintf(file, "%s\n", rooms[i].tenants[j]);
        }
    }
    fclose(file);
}

// Function to update tenant names and payment status
int update_name_data(BoardingHouseRoom rooms[NUM_ROOMS]) {
    FILE *namefile1 = fopen(NAMEDATAFILE, "w");
    if (namefile1 == NULL) {
        printf("Error opening namedata file!\n");
        return 1;
    }

    for (int i = 0; i < NUM_ROOMS; ++i) {
        for (int j = 0; j < rooms[i].num_tenants; ++j) {
            fprintf(namefile1, "%s\n", rooms[i].tenants[j]);
        }
    }

    fclose(namefile1);

    FILE *namefile2 = fopen(UPTENANTNAME, "w");
    if (namefile2 == NULL) {
        printf("Error opening tenant data file!\n");
        return 1;
    }

    for (int i = 0; i < NUM_ROOMS; ++i) {
        for (int j = 0; j < rooms[i].num_tenants; ++j) {
            const char* tenant_name = rooms[i].tenants[j];
            fprintf(namefile2, "Tenant: %s\n", tenant_name);

            for (int k = 0; k < NUM_MONTH; ++k) {
                fprintf(namefile2, "  %s: Not Paid\n", months[k]);
            }

            fprintf(namefile2, "\n");
        }
    }

    fclose(namefile2);

    return 0;
}
int is_valid_day(const char* day) {
    if (strlen(day) != 2) return 0;  // The day should be exactly 2 characters
    if (day[0] < '0' || day[0] > '3' || day[1] < '0' || day[1] > '9') return 0;  // Check digits
    int day_value = atoi(day);  // Convert to integer
    return (day_value >= 1 && day_value <= 31);  // Check valid range
}
void tenantRequestTransfer() {
    new_line();
    BoardingHouseRoom rooms[NUM_ROOMS] = {{0}}; //Initialize or operate the array of the rooms
    int current_room_count = 0;
        // Check if file exists and read data
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) { // If the file doesn't exist, create it and add the header
        printf("Error: Unable to open file %s\n", FILENAME);
        return;
    }

    // Read the rooms from the file
    while (current_room_count < NUM_ROOMS && 
           fscanf(file, "%s %f %d %d\n", rooms[current_room_count].name, 
                  &rooms[current_room_count].price, 
                  &rooms[current_room_count].num_tenants, 
                  &rooms[current_room_count].num_vacant) == 4) {
        current_room_count++;
    }
    fclose(file);
    printf("Current Rooms with a Price and Name:\n");
    for (int i = 0; i < current_room_count; i++) {
        if (strlen(rooms[i].name) > 0 && rooms[i].price > 0) {
            printf("Room %d - Name: %s, Price: %.2f, Vacant Spaces: %d, Number of tenants: %d\n",
                   i + 1, rooms[i].name, rooms[i].price, rooms[i].num_vacant, rooms[i].num_tenants);
        }
    }
    
    load_rooms(rooms);

    int current_room;
    printf("Enter the room index where you're currently booked (1-20): ");
    scanf("%d", &current_room);
    getchar(); // Consume newline

    if (current_room < 1 || current_room > NUM_ROOMS) {
        printf("Invalid room index!\n");
        return;
    }

    printf("Enter your name: ");
    char tenant_name[MAX_DATA_LENGTH];
    fgets(tenant_name, MAX_DATA_LENGTH, stdin);
    tenant_name[strcspn(tenant_name, "\n")] = 0; // Remove newline character

    BoardingHouseRoom *room = &rooms[current_room - 1];
    int tenant_found = 0;
    for (int i = 0; i < room->num_tenants; ++i) {
        if (strcmp(room->tenants[i], tenant_name) == 0) {
            tenant_found = 1;
            break;
        }
    }

    if (!tenant_found) {
        printf("Tenant name not found in the specified room.\n");
        return;
    }

    int new_room;
    printf("Enter the room index where you want to transfer (1-20): ");
    scanf("%d", &new_room);
    getchar(); // Consume newline

    if (new_room < 1 || new_room > NUM_ROOMS) {
        printf("Invalid room index!\n");
        return;
    }

    BoardingHouseRoom *target_room = &rooms[new_room - 1];
    if (target_room->num_vacant == 0) {
        printf("Room is already full.\n");
        return;
    }

    if (target_room->price == 0) {
        printf("This room is not created yet.\n");
        return;
    }

    // Store the transfer request
    FILE *transfer_listing = fopen(TRANSFERREQUEST, "a");
    if (transfer_listing == NULL) {
        printf("Error opening transfer request file!\n");
        return;
    }

    fprintf(transfer_listing, "Tenant: %s from Room %d to Room %d\n", tenant_name, current_room, new_room);
    fclose(transfer_listing);

    printf("Transfer request successfully submitted.\n");
}

void landlordProcessTransfer() {
    FILE *transfer_listing = fopen(TRANSFERREQUEST, "r");
    if (transfer_listing == NULL) {
        printf("Error opening transfer request file!\n");
        return;
    }

    char line[200];
    int request_number = 1;

    printf("Pending transfer requests:\n");
    while (fgets(line, sizeof(line), transfer_listing) != NULL) {
        printf("%d. %s", request_number, line);
        request_number++;
    }

    fclose(transfer_listing);

    int request_choice;
    printf("Enter the transfer request number to accept or delete (0 to exit): ");
    scanf("%d", &request_choice);
    getchar(); // Consume newline

    if (request_choice < 1 || request_choice >= request_number) {
        printf("Invalid request number!\n");
        return;
    }

    printf("Press 1 to accept the transfer, or 2 to delete the request: ");
    int action_choice;
    scanf("%d", &action_choice);
    getchar(); // Consume newline

    FILE *temp_transfer_listing = fopen("temp_" TRANSFERREQUEST, "w");
    if (temp_transfer_listing == NULL) {
        printf("Error opening temporary transfer request file!\n");
        return;
    }

    BoardingHouseRoom rooms[NUM_ROOMS] = {{0}};
    load_rooms(rooms); // Load the current room data

    int current_request = 1;
    transfer_listing = fopen(TRANSFERREQUEST, "r");
    if (transfer_listing == NULL) {
        printf("Error opening transfer request file!\n");
        return;
    }

    while (fgets(line, sizeof(line), transfer_listing) != NULL) {
        if (current_request == request_choice) {
            if (action_choice == 1) { // Accept the transfer request
                // Extract the transfer details from the line
                char tenant_name[MAX_DATA_LENGTH];
                int current_room, new_room;
                sscanf(line, "Tenant: %s from Room %d to Room %d", tenant_name, &current_room, &new_room);

                if (new_room >= 1 && new_room <= NUM_ROOMS) {
                    BoardingHouseRoom *room_from = &rooms[current_room - 1];
                    BoardingHouseRoom *room_to = &rooms[new_room - 1];

                    if (room_to->num_vacant > 0) {
                        room_to->num_tenants++;
                        room_to->num_vacant--;

                        // Add tenant to the new room
                        strncpy(room_to->tenants[room_to->num_tenants - 1], tenant_name, MAX_DATA_LENGTH);

                        // Remove tenant from the old room
                        for (int i = 0; i < room_from->num_tenants; ++i) {
                            if (strcmp(room_from->tenants[i], tenant_name) == 0) {
                                for (int j = i; j < room_from->num_tenants - 1; ++j) {
                                    strcpy(room_from->tenants[j], room_from->tenants[j + 1]);
                                }
                                room_from->num_tenants--;
                                room_from->num_vacant++;
                                break;
                            }
                        }

                        printf("Transfer request accepted!\n");
                        save_rooms(rooms); // Save the updated room data
                    } else {
                        printf("The target room is full. Transfer request cannot be accepted.\n");
                        return;
                    }
                }
            } else if (action_choice == 2) { // Delete the transfer request
                printf("Transfer request deleted.\n");
            }
        } else {
            fprintf(temp_transfer_listing, "%s", line); // Keep other requests in the temporary file
        }
        current_request++;
    }

    fclose(temp_transfer_listing);
    fclose(transfer_listing);

    // Replace the original transfer listing with the updated temporary file
    remove(TRANSFERREQUEST);
    rename("temp_" TRANSFERREQUEST, TRANSFERREQUEST); // Rename the temporary file
}

// Function to add a booking request
// The tenant_booking function
int tenant_booking(BoardingHouseRoom rooms[], int room_count) {
    
    int display_result = display_rooms(rooms, room_count);
    if (display_result != 0) {
        printf("Error displaying rooms.\n");
        return 1;  // Error displaying rooms
    }

    if (display_existing_bookings() != 0) {
        printf("Error displaying existing bookings.\n");
        return 1;  // Return if there's an error displaying bookings
    }

    int room_number = -1;  // Variable to store room number
    char tenant_name[MAX_NAME_LENGTH];
    char date[MAX_DATA_LENGTH];

    while (room_number != 0) {  // Keep asking until user inputs 0 to exit
        FILE *file = fopen(LANDLORDBOOK, "a");  // Open booking file
        if (file == NULL) {
            printf("Error opening file: %s\n", LANDLORDBOOK);
            return 2;  // Error opening file
        }

        printf("Enter room number (1 to %d, or 0 to go back): ", room_count);
        if (scanf("%d", &room_number) != 1) {
            printf("Invalid input. Please enter a number.\n");
            fclose(file);  // Close the file before returning
            continue;
        }

        if (room_number == 0) {
            printf("Exiting booking...\n");
            fclose(file);  // Close the file before exiting
            break;  // Exit the loop
        }

        if (room_number < 1 || room_number > room_count) {
            printf("Invalid room number. Please enter a number between 1 and %d.\n", room_count);
            fclose(file);  // Close the file before returning
            continue;  // Keep asking if invalid room number
        }

        BoardingHouseRoom *selected_room = &rooms[room_number - 1];  // Adjust for 0-based index
        
        if (selected_room->price == 0.00) {  // Check if room is uncreated
            printf("\n\nRoom %d is not created (price is zero). Please choose another room.\n\n", room_number);
            fclose(file);  // Close the file before returning
            continue;  // Keep asking if room is invalid
        }

        if (selected_room->num_vacant == 0) {  // Check if the room is fully occupied
            printf("Room %d is fully occupied. Please choose another room.\n", room_number);
            fclose(file);  // Close the file before returning
            continue;  // Keep asking if the room is full
        }

        printf("Enter tenant's name: ");
        if (scanf("%99s", tenant_name) != 1) {  // Validate input
            printf("Invalid tenant name.\n");
            fclose(file);  // Close the file before returning
            continue;  // Keep asking if invalid input
        }

        int valid_date = 0;  // Variable to indicate if the date is valid
        while (!valid_date) {  // Keep asking until a valid date is entered
            char year[5], month_name[MAX_DATA_LENGTH], day[3];

            printf("Enter year (YYYY): ");
            if (scanf("%99s", year) != 1 || strlen(year) != 4) {  // Validate the year
                printf("Invalid year. Please enter a 4-digit year.\n");
                continue;  // Keep asking if invalid
            }

            printf("Enter month name (January to December): ");
            if (scanf("%99s", month_name) != 1) {  // Validate the month
                printf("Invalid month name.\n");
                continue;  // Keep asking if invalid
            }

            const char *month_number = convert_month_to_number(month_name);  // Convert month to numeric
            if (month_number == NULL) {  // Invalid month name
                printf("Invalid month name. Please enter a valid month (e.g., April).\n");
                continue;  // Keep asking if invalid
            }

            printf("Enter day (01-31): ");
            if (scanf("%99s", day) != 1 || !is_valid_day(day)) {  // Validate the day
                printf("Invalid day. Please enter a valid day (01-31).\n");
                continue;  // Keep asking if invalid
            }

            // Construct the date in "YYYY-MM-DD" format
            snprintf(date, sizeof(date), "%s-%s-%s", year, month_number, day);  // Combine year, month, and day
            valid_date = 1;  // If the date is valid, exit the loop
        }

        fprintf(file, "%s\t\t %s\t\t %s\t\n", selected_room->name, tenant_name, date);  // Add booking to the file

        fclose(file);  // Close the booking file
        printf("Booking request added successfully!\n");
    }

    return 0;  // Success
}

// Function to manage bookings (confirm or delete)
int tenantlistbooking(BoardingHouseRoom rooms[], int room_count) {
    FILE *file = fopen(LANDLORDBOOK, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", LANDLORDBOOK);
        return 1;  // Error opening the booking file
    }

    BookingRequest requests[100];  // Array to hold booking requests
    int request_count = 0;  // Counter for the number of booking requests

    // Read all booking requests
    while (fscanf(file, "%99s %99s %99s", requests[request_count].room_name, 
                  requests[request_count].tenant_name, 
                  requests[request_count].date) != EOF && request_count < 100) {
        request_count++;
    }

    fclose(file);  // Close the file after reading

    if (request_count == 0) {
        printf("No booking requests found.\n");
        return 0;  // No bookings to manage
    }

    printf("Booking Requests:\n");
    for (int i = 0; i < request_count; i++) {
        printf("Booking %d | Room: %s | Tenant: %s | Date: %s\n", i + 1, 
               requests[i].room_name, requests[i].tenant_name, 
               requests[i].date);
    }

    int booking_number;
    printf("Enter the booking number to confirm or delete: ");
    if (scanf("%d", &booking_number) != 1 || booking_number < 1 || booking_number > request_count) {
        printf("Invalid booking number.\n");
        return 1;  // Invalid input
    }

    printf("Confirm (1) or Delete (2) the booking? ");
    int choice;
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Invalid choice.\n");
        return 1;  // Invalid input
    }

    if (choice == 1) {
        // Confirm the booking and get payment information
        printf("Enter total paid: ");
        float total_paid;
        if (scanf("%f", &total_paid) != 1) {
            printf("Invalid total paid.\n");
            return 1;  // Invalid input
        }

        // Find the room and calculate the total balance
        BookingRequest confirmed_request = requests[booking_number - 1];
        BoardingHouseRoom *room = NULL;

        for (int i = 0; i < room_count; i++) {
            if (strcmp(rooms[i].name, confirmed_request.room_name) == 0) {
                room = &rooms[i];
                break;
            }
        }

        if (room == NULL) {
            printf("Room not found.\n");
            return 1;  // Room is not found
        }

        float total_balance = room->price - total_paid;  // Calculate the total balance

        // Store the payment details from the month of the booking in `UPTENANTNAME`
        FILE *tenant_file = fopen(UPTENANTNAME, "a");  // Open in append mode
        if (tenant_file == NULL) {
            printf("Error opening file: %s\n", UPTENANTNAME);
            return 1;  // Error opening the file
        }

        fprintf(tenant_file, "Tenant: %s\n", confirmed_request.tenant_name);
        fprintf(tenant_file, "Room: %s\n", confirmed_request.room_name);
        fprintf(tenant_file, "Date: %s\n", confirmed_request.date);
        fprintf(tenant_file, "Total Paid: %.2f\n", total_paid);
        fprintf(tenant_file, "Total Balance: %.2f\n", total_balance);

        const char *start_month_str = confirmed_request.date + 5;  // Extract the month part from the booking date
        int start_month = atoi(start_month_str);  // Convert to integer

        // Add payment information to each month from the starting month onward
        for (int i = start_month - 1; i < NUM_MONTH; i++) {
            fprintf(tenant_file, "%s: Not Paid\n", months[i]);
            if (i == start_month - 1) {  // The starting month contains the payment details
                fprintf(tenant_file, "Date entry: %s\n", confirmed_request.date);
                fprintf(tenant_file, "Payment Status: Not Paid\n");
                fprintf(tenant_file, "Total Paid: %.2f\n", total_paid);
                fprintf(tenant_file, "Total Balance: %.2f\n", total_balance);
            }
        }

        fprintf(tenant_file, "\n");  // New line at the end of the record
        fclose(tenant_file);  // Close the tenant file

        // Rewrite the room information file
        FILE *room_file = fopen(FILENAME, "w");
        if (room_file == NULL) {
            printf("Error opening file: %s\n", FILENAME);
            return 6;  // Indicates error
        }
        for (int i = 0; i < room_count; i++) {
            if (strcmp(rooms[i].name, requests[booking_number - 1].room_name) == 0) {
                if (rooms[i].num_tenants < MAX_TENANTS) {
                    strcpy(rooms[i].tenants[rooms[i].num_tenants], requests[booking_number - 1].tenant_name);
                    rooms[i].num_tenants++;
                    rooms[i].num_vacant--;
                    printf("Booking confirmed. Tenant '%s' added to room '%s'.\n", 
                           requests[booking_number - 1].tenant_name, rooms[i].name);
                } else {
                    printf("Room '%s' is fully occupied. Cannot add tenant.\n");
                    return 5;  // Indicates error
                }
                break;
            }
        }

        for (int i = 0; i < room_count; i++) {
            fprintf(room_file, "%s %.2f %d %d ", rooms[i].name, rooms[i].price, rooms[i].num_tenants, rooms[i].num_vacant);
            for (int j = 0; j < rooms[i].num_tenants; j++) {
                fprintf(room_file, "%s ", rooms[i].tenants[j]);
            }
            fprintf(room_file, "\n");
        }

        fclose(room_file);

        printf("Booking confirmed! %s is allowed to use the room!\n", confirmed_request.tenant_name);
    }

    // Rewrite the booking list without the confirmed booking
    FILE *booking_file = fopen(LANDLORDBOOK, "w");
    if (booking_file == NULL) {
        printf("Error opening file: %s\n", LANDLORDBOOK);
        return 1;  // Error opening the booking file
    }

    for (int i = 0; i < request_count; i++) {
        if (i != booking_number - 1) {
            fprintf(booking_file, "%s %s %s\n", requests[i].room_name, requests[i].tenant_name, requests[i].date);
        }
    }

    fclose(booking_file);  // Close the booking file
    // Rewrite the room information file
        FILE *room_file = fopen(FILENAME, "w");
        if (room_file == NULL) {
            printf("Error opening file: %s\n", FILENAME);
            return 6;  // Indicates error
        }

        for (int i = 0; i < room_count; i++) {
            fprintf(room_file, "%s %.2f %d %d ", rooms[i].name, rooms[i].price, rooms[i].num_tenants, rooms[i].num_vacant);
            for (int j = 0; j < rooms[i].num_tenants; j++) {
                fprintf(room_file, "%s ", rooms[i].tenants[j]);
            }
            fprintf(room_file, "\n");
        }

        fclose(room_file);
    return 0;  // Success
}


int Roomcreation() {
    new_line();
    int userchoie;

    printf("1 procced to create room\n0 Go Back\n");
    scanf(" %d", &userchoie);
    if(userchoie == 0){
        landlord_workplace();
        return 0;

    }else if(userchoie == 1){
        BoardingHouseRoom rooms[NUM_ROOMS] = {{0}}; // Initialize the room array
    int current_room_count = 0;

    // Read existing rooms from the file
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) { // If the file doesn't exist, create it and add the header
        printf("Error: Unable to open file %s\n", FILENAME);
        return 1;
    }

    // Read the rooms from the file
    while (current_room_count < NUM_ROOMS && 
           fscanf(file, "%s %f %d %d\n", rooms[current_room_count].name, 
                  &rooms[current_room_count].price, 
                  &rooms[current_room_count].num_tenants, 
                  &rooms[current_room_count].num_vacant) == 4) {
        current_room_count++;
    }
    fclose(file);

    // Display only rooms with a valid name and a price greater than zero
    printf("Current Rooms with a Price and Name:\n");
    for (int i = 0; i < current_room_count; i++) {
        if (strlen(rooms[i].name) > 0 && rooms[i].price > 0) {
            printf("Room %d - Name: %s, Price: %.2f, Vacant Spaces: %d, Number of tenants: %d\n",
                   i + 1, rooms[i].name, rooms[i].price, rooms[i].num_vacant, rooms[i].num_tenants);
        }
    }
    getchar();
    // Ask for new room details
    BoardingHouseRoom new_room;
    printf("\nLet's create a new room.\n");

    printf("Enter the room name: ");
    fgets(new_room.name, MAX_DATA_LENGTH, stdin);
    new_room.name[strcspn(new_room.name, "\n")] = 0; // Remove newline character

    printf("Enter the room price: ");
    scanf("%f", &new_room.price);
    getchar(); // Consume newline character

    printf("Enter the number of vacant spaces: ");
    scanf("%d", &new_room.num_vacant);
    getchar(); // Consume newline character

    // Add the new room to the existing rooms
    if (current_room_count < NUM_ROOMS) {
        rooms[current_room_count++] = new_room; // Add the new room to the array
    } else {
        printf("Error: Maximum number of rooms reached.\n");
        return 1;
    }

    // Save the updated room data to the file
    file = fopen(FILENAME, "w"); // Open in write mode to overwrite the entire file
    if (file == NULL) {
        printf("Error: Unable to open file for writing.\n");
        return 1;
    }

    // Write all rooms, including the newly added one
    for (int i = 0; i < current_room_count; i++) {
        if (strlen(rooms[i].name) > 0 && rooms[i].price > 0) { // Only write valid rooms
            fprintf(file, "%s\t %.2f\t %d\t %d\n", rooms[i].name, rooms[i].price, rooms[i].num_tenants, rooms[i].num_vacant);
        }
    }

    fclose(file); // Close the file after writing

    printf("Room '%s' created successfully.\n", new_room.name);

    return 0; // Return 0 to indicate success
    }
}


int Roomediting() {
    BoardingHouseRoom rooms[NUM_ROOMS] = {{0}}; 
        // Check if file exists and read data
    FILE *file = fopen(FILENAME, "r");//open a file in r or Reading mode
    if (file != NULL) {
        for (int i = 0; i < NUM_ROOMS; ++i) {  //this part read the room data from file
            fscanf(file, "%s %f %d %d\n", rooms[i].name, &rooms[i].price, &rooms[i].num_tenants, &rooms[i].num_vacant);
            for (int j = 0; j < rooms[i].num_tenants; ++j) {
                fscanf(file, "%s\n", rooms[i].tenants[j]);
            }
            //display the room information
            printf("Room %d - Name: %s, Price: %.2f, Vacant Spaces: %d, Number of tenants: %d\n",
                i + 1, rooms[i].name, rooms[i].price, rooms[i].num_vacant, rooms[i].num_tenants);
            for (int j = 0; j < rooms[i].num_tenants; ++j) {
                printf("  Tenant %d: %s\n", j + 1, rooms[i].tenants[j]);
            }
        }
        fclose(file);//close the file
    }
    int indexToUpdate = -1;
    while (indexToUpdate != 0) {
        printf("\nEnter the index of the room you want to update (1-20)\nEnter 0 to Back: ");
        scanf("%d", &indexToUpdate);
        getchar(); // Consume newline character

        if (indexToUpdate == 0) {
            landlord_workplace();
            break;
        }

        if (indexToUpdate < 1 || indexToUpdate > NUM_ROOMS) {
            printf("Invalid index!\n");
            continue;
        }

        BoardingHouseRoom *room = &rooms[indexToUpdate - 1];

        printf("Room %d - Name: %s, Price: %.2f, Vacant Spaces: %d, Number of tenants: %d\n",
               indexToUpdate, room->name, room->price, room->num_vacant, room->num_tenants);

        for (int j = 0; j < room->num_tenants; ++j) {
            printf("  Tenant %d: %s\n", j + 1, room->tenants[j]);
        }

        int choice = 0;
        printf("What would you like to update?\n");
        printf("1. Room Name\n");
        printf("2. Price\n");
        printf("3. Vacant Spaces\n");
        printf("4. Number of Tenants\n");
        printf("5. Tenant Name\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter the new room name: ");
                fgets(room->name, MAX_DATA_LENGTH, stdin);
                room->name[strcspn(room->name, "\n")] = 0;
                break;
            case 2:
                printf("Enter the new price: ");
                scanf("%f", &room->price);
                getchar(); // Consume newline
                break;
            case 3:
                printf("Enter the new number of vacant spaces: ");
                scanf("%d", &room->num_vacant);
                getchar(); // Consume newline
                break;
            case 4:
                printf("Enter the new number of tenants: ");
                scanf("%d", &room->num_tenants);
                getchar(); // Consume newline
                break;
            case 5:
                printf("Which tenant would you like to update?\n");
                for (int j = 0; j < room->num_tenants; ++j) {
                    printf("  %d. %s\n", j + 1, room->tenants[j]);
                }

                int tenantToUpdate;
                scanf("%d", &tenantToUpdate);
                getchar(); // Consume newline

                if (tenantToUpdate >= 1 && tenantToUpdate <= room->num_tenants) {
                    printf("Would you like to (1) Update name or (2) Delete tenant? ");
                    int action;
                    scanf("%d", &action);
                    getchar(); // Consume newline

                    if (action == 1) { // Update name
                        printf("Enter the new name for Tenant %d: ", tenantToUpdate);
                        fgets(room->tenants[tenantToUpdate - 1], MAX_DATA_LENGTH, stdin);
                        room->tenants[tenantToUpdate - 1][strcspn(room->tenants[tenantToUpdate - 1], "\n")] = 0;
                    } else if (action == 2) { // Delete tenant
                        for (int k = tenantToUpdate - 1; k < room->num_tenants - 1; ++k) {
                            strcpy(room->tenants[k], room->tenants[k + 1]);
                        }
                        room->num_tenants--; // Decrease the number of tenants
                        room->num_vacant++; // Increase the vacant count
                    } else {
                        printf("Invalid action!\n");
                    }
                } else {
                    printf("Invalid tenant index!\n");
                }
                break;
            default:
                printf("Invalid choice!\n");
                break;
        }

        // Save the updated data to the file
        file = fopen(FILENAME, "w");
        if (file == NULL) {
            printf("Error opening file!\n");
            return 1;
        }

        for (int i = 0; i < NUM_ROOMS; ++i) {
            fprintf(file, "%s %.2f %d %d\n", rooms[i].name, rooms[i].price, rooms[i].num_tenants, rooms[i].num_vacant);
            for (int j = 0; j < rooms[i].num_tenants; ++j) {
                fprintf(file, "%s\n", rooms[i].tenants[j]);
            }
        }

        fclose(file);

        if (update_name_data(rooms) != 0) {
            printf("Error updating name data!\n");
            return 1;
        }
    }
    return 0;
}

// function prototypes for tenant and landlord operations
int tenant();
int tenantbills_management();

// Main function to manage the menu and user choices
int main() {
   int userchoice;

    //display the main menu
    printf("\n\n___________________MAIN MENU________________________\n");
    printf("|\tWelcome to our system!\n|\t\n");
    printf("|If you are experiencing any issue in terms of files not created\n|\tPlease enter 3 to fix error!\n");
    printf("|Press 1 if you're a tenant and 2 if you're a landlord\n");
    printf("|______________________________\n");
    printf("|\t(0) Exit\n|\t(1) Tenant\n|\t(2) Landlord\n|\t(3) Fix File Error\n");
    printf("|______________________________\n");
    printf("|\tEnter your Choice: ");
    scanf("%d", &userchoice);
    getchar(); // Consume newline character

    //handle the user choice
    if (userchoice == 1) {
        tenant();//call the tenant function
    } else if (userchoice == 2) {
        passfor_landlord();//call the landlord password function
        return 0;
    } else if (userchoice == 0) {
        printf("Thanks for using our system!\n");//exit the main function
        return 0;
    }else if(userchoice == 3){
        int result = create_missing_files("."); // Call the function if the condition is met
        if (result == 0) {
            printf("All files created successfully.\n");
        } else {
            printf("An error occurred while creating files.\n");
        }
        } else {
        printf("You chose a different number.\n");

    }

    return 0;// End the main function
}

// Function for tenant operations
int tenant() {
    BoardingHouseRoom rooms[NUM_ROOMS];
    int room_count = 0;  // Initialize room_count to avoid undefined variable error
    int tentchoice;

    // Load rooms and handle errors
    if (Starting_load_rooms(rooms, &room_count) != 0) {
        printf("Error loading rooms.\n");
        return 1;  // Exit if there's an error loading rooms
    }

    printf("_________________________TENANT MENU__________________________\n");
    printf("|\t(0) Exit\n|\t(1) Book for a Room\n|\t(2) Book for RoomTransfer\n|\t(3) Overall Management\n");

    printf("|Enter your choice: ");
    if (scanf("%d", &tentchoice) != 1) {  // Ensure valid input
        printf("Invalid input. Please enter a number.\n");
        return 1;  // Exit on invalid input
    }

    getchar();  // Consume newline character

    if (tentchoice == 1) {
        tenant_booking(rooms, room_count);  // Call booking function with correct arguments
    } else if (tentchoice == 0) {
        return 0;  // Exit if user chooses to exit
    }else if(tentchoice == 2){
       tenantRequestTransfer(); 
    }else if(tentchoice == 3){
        OverAll_Management();
        return 0;
    }

    return 0;  // Success
}
// Function for landlord password verification
int passfor_landlord() {
    char pass[5];
    int attempt = 3;

    printf("_________________________PASSWORD__________________________\n");
    while (attempt > 0) {
        printf("Please enter your password (attempt %d): ", attempt);
        scanf("%s", pass);

        if (strcmp(pass, "1234") == 0) { // Assuming '1234' is the correct password
            printf("Correct password.\n");
            landlord_workplace(); // Call landlord workplace function
            return 0;
        } else {
            printf("Wrong password!\nAttempts remaining: %d\n", attempt - 1);
            attempt--;
        }
    }

    printf("Too many incorrect attempts. Returning to the main menu.\n");
    main(); // Return to main function

    return 0;
}

//=================================================================================================================================================

//function for landlord workplace menu
int landlord_workplace(){
    new_line();
    BoardingHouseRoom rooms[NUM_ROOMS];
    int room_count = 0;  // Initialize room_count to avoid undefined variable error
    int tentchoice;

    // Load rooms and handle errors
    if (Starting_load_rooms(rooms, &room_count) != 0) {
        printf("Error loading rooms.\n");
        return 1;  // Exit if there's an error loading rooms
    }
    
    int landlordchoice;
    //display the landlord workplace menu
    printf("\n\n");
    printf("___________________Landlord Workplace____________________\n");
    printf("|\tWelcome Landlord!\n");
    printf("|\tWhat do you want to do?\n|");
    printf("_________________________________\n");
    printf("|\t(0) Return to Main Menu\n|\t(1) Create room\n|\t(2) Edit Room\n|\t(3) Overall management\n|\t(4) Confirm Booking\n|\t(5) Confirm Transquest\n|");
    printf("_________________________________\n");
    printf("|\tEnter your choice: ");
    scanf(" %d", &landlordchoice);

    //handle the landlord choice
    if( landlordchoice == 1){
        Roomcreation(); //go to room creation and editing
    }else if(landlordchoice == 2){
        Roomediting();
    }else if(landlordchoice == 3){
        OverAll_Management();
    }else if(landlordchoice == 4){
        tenantlistbooking(rooms, room_count);
    }else if(landlordchoice == 0){
        main(); //return to the main menu
    }else if(landlordchoice == 5){
        landlordProcessTransfer();
    }

    return 0;
}

// Placeholder function for tenant bills management
int tenantbills_management() {
    printf("Tenant Bills Management (Placeholder)\n");
    return 0;
}
//____________________________________TENANT MANAGEMENT________________________________________________//

//=================================================================================================================================================

//___________________________ERROR HANDLING CLREATING ALL FILE_________________________________________//
int create_missing_files(const char *folder_path) {
    // Array of file names to check and create
    const char *files[] = {LANDLORDBOOK, NAMEDATAFILE, FILENAME, UPTENANTNAME, TRANSFERREQUEST};
    int num_files = sizeof(files) / sizeof(files[0]);

    // Headers for specific files
    const char *landlordbook_header = "Room Name\t\tTenant Name\t\tYear|Month|Date\n";
    const char *filename_header = "Room Name\tRoom Price\tNum of Occupants\tVacant\n";

    // Iterate over each file name
    for (int i = 0; i < num_files; i++) {
        // Build the full path to the file
        char full_path[256]; // Assuming a max path length of 256
        snprintf(full_path, sizeof(full_path), "%s/%s", folder_path, files[i]);

        // Try to open the file to check if it exists
        FILE *file = fopen(full_path, "r");
        if (file == NULL) {
            // If the file does not exist, create it and write the header if needed
            printf("File '%s' does not exist. Creating it...\n", full_path);
            file = fopen(full_path, "w"); // Create the file
            if (file == NULL) {
                perror("Error creating file");
                return -1; // Return -1 to indicate an error
            }

            // Write appropriate headers
            if (strcmp(files[i], LANDLORDBOOK) == 0) {
                fprintf(file, "%s", landlordbook_header);
            } else if (strcmp(files[i], FILENAME) == 0) {
                fprintf(file, "%s", filename_header);
            }
        } else {
            printf("File '%s' already exists.\n", full_path);
            fclose(file); // Close the file if it exists
        }
    }

    return 0; // Return 0 to indicate success
}
//__________________________ERROR HANDLING CLREATING ALL FILE_________________________________//

//=================================================================================================================================================

//___________________________CHOICES FOR OVERALL DATA DISPLAY________________________________//
int OverAll_Management(){
    BoardingHouseRoom rooms[NUM_ROOMS];
    int room_count = 0;  // Initialize room_count to avoid undefined variable error

    // Load rooms and handle errors
    if (Starting_load_rooms(rooms, &room_count) != 0) {
        printf("Error loading rooms.\n");
        return 1;  // Exit if there's an error loading rooms
    }
    int userint;
    printf("|_________________________________\n");
    printf("|Choose what you want to display\n");
    printf("|\t(0) Exit\n");
    printf("|\t(1) Overall room management\n");
    printf("|\t(2) Overall Tenant Management\n");
    printf("|\t(3) Display all\n");
    printf("|Enter your choice: ");
    scanf(" %d", &userint);

    if(userint == 1){
        printf("\n_________________________OVERALL ROOM DATA______________________________\n");
        Room_management();
    }else if(userint == 2){
        Tenant_OverAllmanagement();
    }else if(userint == 3){
        printf("\n_________________________OVERALL ROOM DATA______________________________\n");
        display_rooms(rooms, room_count);   //got to overall management
        tenant_manage();
    }else if(userint == 0){
        return 0;
    }
    
}
//___________________________CHOICES FOR OVERALL DATA DISPLAY________________________________//

//=================================================================================================================================================

//___________________________________ROOM DATA DISPLAY______________________________________//
void load_Onlyrooms(BoardingHouseRoom rooms[]) {
    printf("\n_________________________OVERALL ROOM DATA______________________________\n");
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Error opening user input file!\n");
        return;
    }
    for (int i = 0; i < NUM_ROOMS; ++i) {
        fscanf(file, "%s %f %d %d\n", rooms[i].name, &rooms[i].price, &rooms[i].num_tenants, &rooms[i].num_vacant);
        for (int j = 0; j < rooms[i].num_tenants; ++j) {
            fscanf(file, "%s\n", rooms[i].tenants[j]);
        }
    }
    fclose(file);
}
int Room_management(){
    new_line();
    BoardingHouseRoom rooms[NUM_ROOMS] = {{0}};
 load_Onlyrooms(rooms);

    // Display all rooms
    printf("All rooms:\n");
    for (int i = 0; i < NUM_ROOMS; ++i) {
        printf("Room %d - Name: %s, Price: %.2f, Vacant Spaces: %d, Number of tenants: %d\n",
               i + 1, rooms[i].name, rooms[i].price, rooms[i].num_vacant, rooms[i].num_tenants);
    }
    OverAll_Management();
    return 0;
}
//___________________________________ROOM DATA DISPLAY______________________________________//

//=================================================================================================================================================

//___________________________________TENANT DATA DISPLAY______________________________________//
int Tenant_OverAllmanagement(){
    new_line();
    printf("\n_________________________OVERALL TENANT DATA______________________________\n");
     FILE *file = fopen(UPTENANTNAME, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", UPTENANTNAME);
        return 1; // Exit with error code if file can't be opened
    }
    TenantData Tenantdata[MAX_TENANTS] = {{0}}; // Array of tenant data structures
    int tenant_count = 0; // Number of tenants processed
    char line[MAX_DATA_LENGTH]; // Buffer for reading lines

    while (fgets(line, sizeof(line), file) != NULL) { // Read lines from the file
        printf("\t%s", line); // Debug print to show what is being read

        if (strncmp(line, "Tenant:", 7) == 0) {
            // Increment tenant count only when a new tenant is found
            if (tenant_count < MAX_TENANTS) {
                if (tenant_count > 0) {
                    tenant_count++;
                }
                // Reset all data for the new tenant
                memset(&Tenantdata[tenant_count], 0, sizeof(TenantData));

                // Extract tenant name
                sscanf(line, "Tenant: %s", Tenantdata[tenant_count].Tname);
            } else {
                printf("Maximum tenant count reached. Stopping further processing.\n");
                break; // Stop if the maximum number of tenants is reached
            }
        } else if (strncmp(line, "Room:", 5) == 0) {
            sscanf(line, "Room: %s", Tenantdata[tenant_count].Rname);
        } else if (strncmp(line, "Date:", 5) == 0) {
            sscanf(line, "Date: %s", Tenantdata[tenant_count].Date);
        } else if (strncmp(line, "Total Paid:", 11) == 0) {
            sscanf(line, "Total Paid: %.2f", &Tenantdata[tenant_count].ToPaid);
        } else if (strncmp(line, "Total Balance:", 14) == 0) {
            sscanf(line, "Total Balance: %.2f", &Tenantdata[tenant_count].ToBalance);
        } else {
            for (int i = 0; i < NUM_MONTH; i++) {
                if (strncmp(line, months[i], strlen(months[i])) == 0) {
                    sscanf(line, "%s", Tenantdata[tenant_count].monthStats[i]);
                    break;
                }
            }
        }
    }
    fclose(file);
    OverAll_Management();

    return 0; // Success
}
//___________________________________TENANT DATA DISPLAY______________________________________//

int tenant_manage(){
    printf("\n_________________________OVERALL TENANT DATA______________________________\n");
     FILE *file = fopen(UPTENANTNAME, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", UPTENANTNAME);
        return 1; // Exit with error code if file can't be opened
    }
    TenantData Tenantdata[MAX_TENANTS] = {{0}}; // Array of tenant data structures
    int tenant_count = 0; // Number of tenants processed
    char line[MAX_DATA_LENGTH]; // Buffer for reading lines

    while (fgets(line, sizeof(line), file) != NULL) { // Read lines from the file
        printf("\t%s", line); // Debug print to show what is being read

        if (strncmp(line, "Tenant:", 7) == 0) {
            // Increment tenant count only when a new tenant is found
            if (tenant_count < MAX_TENANTS) {
                if (tenant_count > 0) {
                    tenant_count++;
                }
                // Reset all data for the new tenant
                memset(&Tenantdata[tenant_count], 0, sizeof(TenantData));

                // Extract tenant name
                sscanf(line, "Tenant: %s", Tenantdata[tenant_count].Tname);
            } else {
                printf("Maximum tenant count reached. Stopping further processing.\n");
                break; // Stop if the maximum number of tenants is reached
            }
        } else if (strncmp(line, "Room:", 5) == 0) {
            sscanf(line, "Room: %s", Tenantdata[tenant_count].Rname);
        } else if (strncmp(line, "Date:", 5) == 0) {
            sscanf(line, "Date: %s", Tenantdata[tenant_count].Date);
        } else if (strncmp(line, "Total Paid:", 11) == 0) {
            sscanf(line, "Total Paid: %.2f", &Tenantdata[tenant_count].ToPaid);
        } else if (strncmp(line, "Total Balance:", 14) == 0) {
            sscanf(line, "Total Balance: %.2f", &Tenantdata[tenant_count].ToBalance);
        } else {
            for (int i = 0; i < NUM_MONTH; i++) {
                if (strncmp(line, months[i], strlen(months[i])) == 0) {
                    sscanf(line, "%s", Tenantdata[tenant_count].monthStats[i]);
                    break;
                }
            }
        }
    }
    fclose(file);
    OverAll_Management();

    return 0; // Success
}
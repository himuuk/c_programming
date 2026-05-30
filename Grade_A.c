#include <stdio.h>
#include <ctype.h>
#include <locale.h>
#include <windows.h>

int main() {

    setlocale(LC_ALL, "en-GB");
    SetConsoleOutputCP(CP_UTF8);

    char option, repeat;
    char zone, ticketType, audioGuide;
    int price = 0, quantity;
    double totalCostBeforeDiscount;
    double discountRate = 0.15;   // 15% discount
    double discountAmount;
    double totalCost;
    double adOnCost = 4.50;
    int valid;

    do {
        printf("\n--- City Aquarium Ticketing ---\n");
        printf("1. Book Tickets\n");
        printf("2. View Ticket Prices\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf(" %c", &option);
        option = toupper(option);

        switch (option) {

            //------- OPTION 1: Book Tickets--------
            case '1':
                valid = 1;

                printf("\nOption 1: Book Tickets\n");

                printf("Enter zone (S=Sharks, R=Reefs, P=Penguins): ");
                scanf(" %c", &zone);
                zone = toupper(zone);

                printf("Enter ticket type (N=Normal, E=Express): ");
                scanf(" %c", &ticketType);
                ticketType = toupper(ticketType);

                printf("Enter quantity: ");
                scanf("%d", &quantity);

                if (quantity <= 0) {
                    printf("Invalid quantity.\n");
                    break;
                }

                printf("Add audio guide (£4.50 per ticket)? (y/n): ");
                scanf(" %c", &audioGuide);
                audioGuide = toupper(audioGuide);

                /* Price logic */
                switch (zone) {
                    case 'S':
                        printf("\nZone: Sharks\n");
                        if (ticketType == 'N') price = 22;
                        else if (ticketType == 'E') price = 32;
                        else valid = 0;
                        break;

                    case 'R':
                        printf("\nZone: Reefs\n");
                        if (ticketType == 'N') price = 18;
                        else if (ticketType == 'E') price = 28;
                        else valid = 0;
                        break;

                    case 'P':
                        printf("\nZone: Penguins\n");
                        if (ticketType == 'N') price = 16;
                        else if (ticketType == 'E') price = 26;
                        else valid = 0;
                        break;

                    default:
                        valid = 0;
                }

                if (!valid) {
                    printf("Invalid zone or ticket type.\n");
                    break;
                }

                /* -------Calculations------- */
                totalCostBeforeDiscount = price * quantity;

                if (quantity >= 5) {
                    discountAmount = totalCostBeforeDiscount * discountRate;
                } else {
                    discountAmount = 0;
                }

                totalCost = totalCostBeforeDiscount - discountAmount;
                

                if (audioGuide == 'Y') {
                    totalCost += adOnCost * quantity;
                }

                /* -----Summary----- */
                printf("Ticket Type: %s\n", ticketType == 'N' ? "Standard" : "Express");
                printf("Tickets: %d\n", quantity);
                printf("Per ticket price: £%d\n", price);
                printf("Before Discount: £%.2f\n", totalCostBeforeDiscount);
                printf("Discount: £%.2f\n", discountAmount);
                printf("Add-on: £%.2f\n",
                       (audioGuide == 'Y') ? adOnCost * quantity : 0.0);
                printf("Final Total: £%.2f\n", totalCost);
                break;

            /* -------- Option 2: Price Table -------- */
            case '2':

                printf("\n--- Ticket Price Table ---\n");
            printf("        Sharks  Reefs  Penguins\n");
            printf("Standard   22      18       16\n");
            printf("Express    32      28       26\n");
                break;
               

            /* -------- Option 3: EXIT-------- */
            case '3':
                printf("Goodbye!n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }

        printf("\nReturn to menu? (y/n): ");
        scanf(" %c", &repeat);
        repeat = tolower(repeat);

    } while (repeat == 'y');

    printf("\nThank you!\n");
    return 0;
}
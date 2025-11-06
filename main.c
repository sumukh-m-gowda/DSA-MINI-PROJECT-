#include <stdio.h>
#include <stdlib.h>
#include "traffic.h"

int main() {
    node* root = NULL;
    int choice;
    char license[LICENSE_LEN];
    
    printf("=== Digital Traffic Fine and Challan Management System ===\n");
    
    while (1) {
        printf("\n--- Main Menu ---\n");
        printf("1. Register Vehicle\n");
        printf("2. Search Vehicle\n");
        printf("3. Remove Vehicle\n");
        printf("4. Display All Vehicles\n");
        printf("5. Add Challan\n");
        printf("6. Pay Fine\n");
        printf("7. View Offense History\n");
        printf("8. View Payment History\n");
        printf("9. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                Vehicle* v = createVehicle();
                if (!v) {
                    printf("Memory error!\n");
                    break;
                }
                if (searchVehicle(root, v->license_number)) {
                    printf("Vehicle with this license already exists!\n");
                    free(v);
                } else {
                    root = insertVehicle(root, v);
                    printf("Vehicle registered successfully!\n");
                }
                break;
            }
            
            case 2:
                printf("Enter License Number to search: ");
                scanf("%s", license);
                node* result = searchVehicle(root, license);
                if (result && result->data)
                    printVehicle(result->data);
                else
                    printf("Vehicle not found.\n");
                break;
                
            case 3:
                printf("Enter License Number to remove: ");
                scanf("%s", license);
                root = deleteVehicle(root, license);
                printf("Vehicle removed if existed.\n");
                break;
                
            case 4:
                printf("\n--- All Registered Vehicles ---\n");
                inorderTraversal(root);
                break;
                
            case 5:
                addChallan(root);
                break;
                
            case 6:
                payFine(root);
                break;
                
            case 7:
                viewOffenseHistory(root);
                break;
                
            case 8:
                viewPaymentHistory();
                break;
                
            case 9:
                freeTree(root);
                freePaymentStack();  // This line was causing the warning
                printf("Thank you for using Traffic Management System!\n");
                exit(0);
                
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}
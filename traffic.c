#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "traffic.h"

PaymentStack* payment_top = NULL;

node* createNode(Vehicle* data) {
    node* newNode = (node*)malloc(sizeof(node));
    if (!newNode) return NULL;
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

node* insertVehicle(node* root, Vehicle* data) {
    if (!root) return createNode(data);
    
    int cmp = strcmp(data->license_number, root->data->license_number);
    if (cmp < 0)
        root->left = insertVehicle(root->left, data);
    else if (cmp > 0)
        root->right = insertVehicle(root->right, data);
    return root;
}

node* searchVehicle(node* root, const char* license_number) {
    if (!root) return NULL;
    
    int cmp = strcmp(license_number, root->data->license_number);
    if (cmp == 0) return root;
    if (cmp < 0) return searchVehicle(root->left, license_number);
    return searchVehicle(root->right, license_number);
}

node* findMin(node* root) {
    while (root && root->left) root = root->left;
    return root;
}

node* deleteVehicle(node* root, const char* license_number) {
    if (!root) return NULL;
    
    int cmp = strcmp(license_number, root->data->license_number);
    if (cmp < 0)
        root->left = deleteVehicle(root->left, license_number);
    else if (cmp > 0)
        root->right = deleteVehicle(root->right, license_number);
    else {
        if (!root->left || !root->right) {
            node* temp = root->left ? root->left : root->right;
            
            Challan* current = root->data->challan_list;
            while (current) {
                Challan* next = current->next;
                free(current);
                current = next;
            }
            
            free(root->data);
            free(root);
            return temp;
        }
        
        node* temp = findMin(root->right);
        *(root->data) = *(temp->data);
        root->right = deleteVehicle(root->right, temp->data->license_number);
    }
    return root;
}

void printVehicle(Vehicle* v) {
    if (!v) return;
    printf("\n--- Vehicle Details ---\n");
    printf("License: %s\n", v->license_number);
    printf("Type: %s\n", v->vehicle_type);
    printf("Owner: %s\n", v->owner_name);
    printf("Address: %s\n", v->address);
    printf("Phone: %s\n", v->phone);
}

Vehicle* createVehicle() {
    Vehicle* v = (Vehicle*)malloc(sizeof(Vehicle));
    if (!v) return NULL;
    
    printf("\n--- Register New Vehicle ---\n");
    printf("Enter License Number: ");
    scanf("%s", v->license_number);
    printf("Enter Vehicle Type: ");
    scanf("%s", v->vehicle_type);
    printf("Enter Owner Name: ");
    scanf("%s", v->owner_name);
    getchar();
    printf("Enter Address: ");
    fgets(v->address, ADDRESS_LEN, stdin);
    v->address[strcspn(v->address, "\n")] = 0;
    printf("Enter Phone: ");
    scanf("%s", v->phone);
    
    v->challan_list = NULL;
    return v;
}

void addChallan(node* root) {
    char license[LICENSE_LEN];
    printf("Enter License Number: ");
    scanf("%s", license);
    
    node* vehicle_node = searchVehicle(root, license);
    if (!vehicle_node) {
        printf("Vehicle not found!\n");
        return;
    }
    
    Challan* new_challan = (Challan*)malloc(sizeof(Challan));
    if (!new_challan) {
        printf("Memory error!\n");
        return;
    }
    
    printf("\n--- Add Challan ---\n");
    printf("Enter Challan ID: ");
    scanf("%d", &new_challan->challan_id);
    getchar();
    printf("Enter Violation: ");
    fgets(new_challan->violation, VIOLATION_LEN, stdin);
    new_challan->violation[strcspn(new_challan->violation, "\n")] = 0;
    printf("Enter Fine Amount: ");
    scanf("%f", &new_challan->amount);
    printf("Enter Date (YYYY-MM-DD): ");
    scanf("%s", new_challan->date);
    new_challan->paid = 0;
    new_challan->next = NULL;
    
    if (!vehicle_node->data->challan_list) {
        vehicle_node->data->challan_list = new_challan;
    } else {
        Challan* current = vehicle_node->data->challan_list;
        while (current->next) current = current->next;
        current->next = new_challan;
    }
    
    printf("Challan added successfully!\n");
}

void payFine(node* root) {
    char license[LICENSE_LEN];
    int challan_id;
    
    printf("Enter License Number: ");
    scanf("%s", license);
    printf("Enter Challan ID to pay: ");
    scanf("%d", &challan_id);
    
    node* vehicle_node = searchVehicle(root, license);
    if (!vehicle_node) {
        printf("Vehicle not found!\n");
        return;
    }
    
    Challan* current = vehicle_node->data->challan_list;
    while (current) {
        if (current->challan_id == challan_id) {
            if (current->paid) {
                printf("Challan already paid!\n");
                return;
            }
            
            current->paid = 1;
            printf("Fine of ₹%.2f paid successfully!\n", current->amount);
            pushPayment(challan_id, license, current->amount, current->date);
            return;
        }
        current = current->next;
    }
    
    printf("Challan ID not found!\n");
}

void viewOffenseHistory(node* root) {
    char license[LICENSE_LEN];
    printf("Enter License Number: ");
    scanf("%s", license);
    
    node* vehicle_node = searchVehicle(root, license);
    if (!vehicle_node) {
        printf("Vehicle not found!\n");
        return;
    }
    
    printVehicle(vehicle_node->data);
    
    Challan* current = vehicle_node->data->challan_list;
    if (!current) {
        printf("No challans found.\n");
        return;
    }
    
    printf("\n--- Offense History ---\n");
    float total_paid = 0, total_unpaid = 0;
    while (current) {
        printf("Challan ID: %d\n", current->challan_id);
        printf("Violation: %s\n", current->violation);
        printf("Amount: ₹%.2f\n", current->amount);
        printf("Date: %s\n", current->date);
        printf("Status: %s\n\n", current->paid ? "PAID" : "UNPAID");
        
        if (current->paid) total_paid += current->amount;
        else total_unpaid += current->amount;
        
        current = current->next;
    }
    
    printf("Total Paid: ₹%.2f\n", total_paid);
    printf("Total Pending: ₹%.2f\n", total_unpaid);
}

void pushPayment(int challan_id, const char* license_number, float amount, const char* date) {
    PaymentStack* new_payment = (PaymentStack*)malloc(sizeof(PaymentStack));
    if (!new_payment) return;
    
    new_payment->challan_id = challan_id;
    strcpy(new_payment->license_number, license_number);
    new_payment->amount = amount;
    strcpy(new_payment->date, date);
    new_payment->next = payment_top;
    payment_top = new_payment;
}

void viewPaymentHistory() {
    if (!payment_top) {
        printf("No payment history available.\n");
        return;
    }
    
    printf("\n--- Payment History (Recent First) ---\n");
    PaymentStack* current = payment_top;
    while (current) {
        printf("Challan ID: %d\n", current->challan_id);
        printf("License: %s\n", current->license_number);
        printf("Amount: ₹%.2f\n", current->amount);
        printf("Date: %s\n\n", current->date);
        current = current->next;
    }
}

void inorderTraversal(node* root) {
    if (root) {
        inorderTraversal(root->left);
        printVehicle(root->data);
        inorderTraversal(root->right);
    }
}

void freeTree(node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    
    Challan* current = root->data->challan_list;
    while (current) {
        Challan* next = current->next;
        free(current);
        current = next;
    }
    
    free(root->data);
    free(root);
}

// ADDED THIS FUNCTION TO FIX THE WARNING
void freePaymentStack() {
    while (payment_top) {
        PaymentStack* temp = payment_top;
        payment_top = payment_top->next;
        free(temp);
    }
}
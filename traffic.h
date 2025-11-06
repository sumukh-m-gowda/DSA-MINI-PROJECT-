#ifndef TRAFFIC_H
#define TRAFFIC_H

#define NAME_LEN 50
#define ADDRESS_LEN 100
#define VIOLATION_LEN 100
#define VEHICLE_LEN 20
#define LICENSE_LEN 20

typedef struct Challan {
    int challan_id;
    char violation[VIOLATION_LEN];
    float amount;
    int paid;
    char date[11];
    struct Challan* next;
} Challan;

typedef struct Vehicle {
    char license_number[LICENSE_LEN];
    char vehicle_type[VEHICLE_LEN];
    char owner_name[NAME_LEN];
    char address[ADDRESS_LEN];
    char phone[15];
    Challan* challan_list;
} Vehicle;

typedef struct node {
    Vehicle* data;
    struct node* left;
    struct node* right;
} node;

// BST Operations
node* createNode(Vehicle* data);
node* insertVehicle(node* root, Vehicle* data);
node* searchVehicle(node* root, const char* license_number);
node* deleteVehicle(node* root, const char* license_number);
void inorderTraversal(node* root);
void freeTree(node* root);

// Vehicle & Challan Operations
Vehicle* createVehicle();
void printVehicle(Vehicle* v);
void addChallan(node* root);
void payFine(node* root);
void viewOffenseHistory(node* root);

// Payment Stack
typedef struct PaymentStack {
    int challan_id;
    char license_number[LICENSE_LEN];
    float amount;
    char date[11];
    struct PaymentStack* next;
} PaymentStack;

void pushPayment(int challan_id, const char* license_number, float amount, const char* date);
void viewPaymentHistory();
void freePaymentStack();  // ADDED THIS LINE

#endif
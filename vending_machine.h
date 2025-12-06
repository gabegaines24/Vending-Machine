#ifndef VENDING_H
#define VENDING_H

// Define constants
#define MAX_ITEMS 20
#define MAX_QUANTITY 10

// Enum for labels A0, A1, ..., A19
const enum labels {
    A0, A1, A2, A3, A4, A5, A6, A7, A8, A9,
    A10, A11, A12, A13, A14, A15, A16, A17, A18, A19
};



// Item structure
typedef struct {
    char name[50];
    float price;
} item;

// Function declarations
int checkLabel(enum labels label);
float checkPrice(enum labels label);
int checkQuantity(enum labels label);
item purchase(enum labels label, float money);
int restock(enum labels label, item newItem, int quantity);

#endif
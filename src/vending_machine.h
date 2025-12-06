#ifndef VENDING_H
#define VENDING_H

#define MAX_ITEMS 20
#define MAX_QUANTITY 10

enum labels {
    A0, A1, A2, A3, A4, A5, A6, A7, A8, A9,
    A10, A11, A12, A13, A14, A15, A16, A17, A18, A19
};

typedef struct {
    char *name;
    float price;
} item;

typedef struct {
    item product;  // MUST be lowercase 'item'
    int quantity;
} slot;

// Add this line so tests can access vendingMachine
extern slot vendingMachine[MAX_ITEMS];

int checkLabel(enum labels label);
float checkPrice(enum labels label);
int checkQuantity(enum labels label);
item purchase(enum labels label, float money);
int restock(enum labels label, item newItem, int quantity);

#endif

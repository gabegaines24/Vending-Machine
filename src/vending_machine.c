#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vending_machine.h"

//seed data
slot vendingMachine[MAX_ITEMS] = {
    {{"Chips", 1.50}, 8},
    {{"Soda", 1.25}, 10},
    {{"Candy Bar", 0.75}, 7},
    {{"Water", 1.00}, 10},
    {{"Cookies", 2.00}, 5},
    {{"Gum", 0.50}, 9},
    {{"Pretzels", 1.75}, 6},
    {{"Juice", 2.25}, 4},
    {{"Granola Bar", 1.50}, 8},
    {{"Trail Mix", 2.50}, 3},
    {{"Crackers", 1.25}, 7},
    {{"Mints", 0.75}, 10},
    {{"Popcorn", 1.00}, 5},
    {{"Nuts", 2.75}, 4},
    {{"Chocolate", 2.00}, 6},
    {{"Energy Drink", 3.00}, 8},
    {{"Fruit Snack", 1.25}, 9},
    {{"Beef Jerky", 3.50}, 2},
    {{"Protein Bar", 2.50}, 5},
    {{"Coffee", 2.00}, 7}
};

int checkLabel(enum labels label){
    return (label >= 0 && label < MAX_ITEMS);
}

float checkPrice(enum labels label){
    //check if label is not valid
    if (!checkLabel(label)){
        return -1.0;
    }
    return vendingMachine[label].product.price;


int checkQuantity(enum labels label){
    //check if label is not valid
    if (!checkLabel(label)){
        return -1;
    }
    return vendingMachine[label].quantity;
}

item purchase(enum labels label, float money){
    //not a valid label, quantity is less than 0 or not enough money
    if (!checkLabel(label) || vendingMachine[label].quantity <= 0 || 
        money < vendingMachine[label].product.price) {
        item nullItem = {"", 0.0};
        return nullItem;
    }
    //subtract 1 from quantity and return product
    vendingMachine[label].quantity -= 1;
    return vendingMachine[label].product;
}

int restock(enum labels label, item newItem, int quantity) {
    //check if bad label
    if (!checkLabel(label)) {
        return quantity;
    }
    //set the label = item newItem
    vendingMachine[label].product = newItem;
    //new total not considering the max quantity
    int newTotal = vendingMachine[label].quantity + quantity;
    
    //logic for exceeding max quantity
    if (newTotal > MAX_QUANTITY) {
        int excess = newTotal - MAX_QUANTITY;
        vendingMachine[label].quantity = MAX_QUANTITY;
        return excess;
    }
    //else set the new total and return 0
    vendingMachine[label].quantity = newTotal;
    return 0;
}

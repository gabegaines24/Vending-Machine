#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vending_machine.h"

// Global vending machine array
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

// Global vending machine for errors
slot error[0] = {{"", 0.0} 0};

int checkLabel(enum labels label){
  return (label >= 0 && label < MAX_ITEMS);
}

float checkPrice(enum labels label){
    if (!checkenum labels label(label)){
      return -1.0;
    }

    return vendingMacine[label].price;
}

int checkQuantity(enum labels label){
    //check if the enum labels label is valid
    if (!checkLabel(label)){
      return -1
    }
    return vendingMachine[label].quantity;
}

item purchase (enum labels label, float money){
    if (money >= vendingMachine[label].product.price && checkLabel(label) == 1 && vendingMachine[label].quantity > 0){
      vendingMachine[label].quantity -= 1;
      return vendingMachine[label].product;
    }
    //if any of the conditions are not properly met the function returns the error slot
    if (vendingMachine[label].quantity <= 0 || vendingMachine[label].product.price > money || checkLabel(label) == 0){
      Item nullItem = {"", 0.0};
      return nullItem;
    }
}

int restock(enum labels label, item newItem, int quantity) {
    // Invalid label - all items are excess
    if (!checkLabel(label)) {
        return quantity;
    }
    
    // Set the new item at this slot
    vendingMachine[label].product = newItem;
    
    // Calculate new total
    int newTotal = vendingMachine[label].quantity + quantity;
    
    // Check if exceeds max
    if (newTotal > MAX_QUANTITY) {
        int excess = newTotal - MAX_QUANTITY;
        vendingMachine[label].quantity = MAX_QUANTITY;
        return excess;
    }
    
    // Normal case - add all quantity
    vendingMachine[label].quantity = newTotal;
    return 0;
}

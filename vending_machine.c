#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vending_machine.h"

// Global arrays to store vending machine data
item slots[MAX_ITEMS] = {
    {"Chips", 1.50},
    {"Soda", 1.25},
    {"Candy Bar", 0.75},
    {"Water", 1.00},
    {"Cookies", 2.00},
    {"Gum", 0.50},
    {"Pretzels", 1.75},
    {"Juice", 2.25},
    {"Granola Bar", 1.50},
    {"Trail Mix", 2.50},
    {"Crackers", 1.25},
    {"Mints", 0.75},
    {"Popcorn", 1.00},
    {"Nuts", 2.75},
    {"Chocolate", 2.00},
    {"Energy Drink", 3.00},
    {"Fruit Snack", 1.25},
    {"Beef Jerky", 3.50},
    {"Protein Bar", 2.50},
    {"Coffee", 2.00}
};

int quantities[MAX_ITEMS] = {8, 10, 7, 10, 5, 9, 6, 4, 8, 3, 7, 10, 5, 4, 6, 8, 9, 2, 5, 7};




int checkLabel(label){
    char *pLabel = label;
    //skip 'A' and convert to integer
    int numLabel = atoi(pLabel+1);

    //compare, return 1 if true
    return (numLabel >= 0 && numLabel < 20);
}

float checkPrice(label){
    if (!checkLabel(label)){
        return 0.0;
    }
    char *pLabel = label;
    //skip 'A' and convert to integer
    int numLabel = atoi(pLabel+1);
    char *itemPointer = slots[numLabel];;

}

int main(){

}
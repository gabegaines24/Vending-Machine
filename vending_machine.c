#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vending_machine.h"

int checkLabel(labels){
    char *pLabel = labels;
    int numLabel = atoi(pLabel+1);

    return (numLabel >= 0 && numLabel < 20);
}

int main(){

}
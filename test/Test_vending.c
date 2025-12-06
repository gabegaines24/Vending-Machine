#include "../../../Unity/src/unity.h"
#include "../src/vending_machine.h"
#include <stdio.h>

void setUp(void) {}
void tearDown(void) {}

// ========== checkLabel Tests ========== //
void test_checkLabel_valid_A0(void) {
    TEST_ASSERT_EQUAL(1, checkLabel(A0));
}

void test_checkLabel_valid_A5(void) {
    TEST_ASSERT_EQUAL(1, checkLabel(A5));
}

void test_checkLabel_valid_A19(void) {
    TEST_ASSERT_EQUAL(1, checkLabel(A19));
}

void test_checkLabel_invalid_A20(void) {
    TEST_ASSERT_EQUAL(0, checkLabel(A20));
}

void test_checkLabel_invalid_negative(void) {
    TEST_ASSERT_EQUAL(0, checkLabel(-1));
}

// ========== checkPrice Tests ==========
void test_checkPrice_valid_A0(void) {
    TEST_ASSERT_EQUAL_FLOAT(1.50, checkPrice(A0));
}

void test_checkPrice_valid_A1(void) {
    TEST_ASSERT_EQUAL_FLOAT(1.25, checkPrice(A1));
}

void test_checkPrice_valid_A14(void) {
    TEST_ASSERT_EQUAL_FLOAT(2.00, checkPrice(A14));
}

void test_checkPrice_invalid_label(void) {
    TEST_ASSERT_EQUAL_FLOAT(-1.0, checkPrice(A20));
}

/ ========== checkQuantity Tests ==========
void test_checkQuantity_valid_A0(void) {
    TEST_ASSERT_EQUAL(8, checkQuantity(A0));
}

void test_checkQuantity_valid_A1(void) {
    TEST_ASSERT_EQUAL(10, checkQuantity(A1));
}

void test_checkQuantity_invalid_label(void) {
    TEST_ASSERT_EQUAL(-1, checkQuantity(A20));
}

// ========== purchase Tests ==========
void test_purchase_successful(void) {
    // Save original quantity
    int original_qty = vendingMachine[A0].quantity;
    
    item purchased = purchase(A0, 2.00);
    
    TEST_ASSERT_EQUAL_STRING("Chips", purchased.name);
    TEST_ASSERT_EQUAL_FLOAT(1.50, purchased.price);
    TEST_ASSERT_EQUAL(original_qty - 1, vendingMachine[A0].quantity);
}

void test_purchase_exact_money(void) {
    int original_qty = vendingMachine[A1].quantity;
    
    item purchased = purchase(A1, 1.25);
    
    TEST_ASSERT_EQUAL_STRING("Soda", purchased.name);
    TEST_ASSERT_EQUAL_FLOAT(1.25, purchased.price);
    TEST_ASSERT_EQUAL(original_qty - 1, vendingMachine[A1].quantity);
}

void test_purchase_insufficient_money(void) {
    int original_qty = vendingMachine[A0].quantity;
    
    item purchased = purchase(A0, 1.00);
    
    TEST_ASSERT_EQUAL_STRING("", purchased.name);
    TEST_ASSERT_EQUAL_FLOAT(0.0, purchased.price);
    TEST_ASSERT_EQUAL(original_qty, vendingMachine[A0].quantity); // Quantity unchanged
}

void test_purchase_invalid_label(void) {
    item purchased = purchase(A20, 5.00);
    
    TEST_ASSERT_EQUAL_STRING("", purchased.name);
    TEST_ASSERT_EQUAL_FLOAT(0.0, purchased.price);
}

void test_purchase_zero_quantity(void) {
    // Set quantity to 0
    vendingMachine[A2].quantity = 0;
    
    item purchased = purchase(A2, 5.00);
    
    TEST_ASSERT_EQUAL_STRING("", purchased.name);
    TEST_ASSERT_EQUAL_FLOAT(0.0, purchased.price);
    
    // Restore original quantity
    vendingMachine[A2].quantity = 7;
}

// ========== restock Tests ==========
void test_restock_normal(void) {
    item chocolate = {"Chocolate", 2.00};
    int result = restock(A3, chocolate, 5);
    
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL_STRING("Chocolate", vendingMachine[A3].product.name);
    TEST_ASSERT_EQUAL_FLOAT(2.00, vendingMachine[A3].product.price);
    TEST_ASSERT_EQUAL(15, vendingMachine[A3].quantity); // Was 10, added 5
}

void test_restock_exceeds_max(void) {
    item chocolate = {"Chocolate", 2.00};
    
    // First restock to set quantity to 10
    vendingMachine[A4].quantity = 5;
    int result = restock(A4, chocolate, 8);
    
    TEST_ASSERT_EQUAL(3, result); // 5 + 8 = 13, excess = 3
    TEST_ASSERT_EQUAL_STRING("Chocolate", vendingMachine[A4].product.name);
    TEST_ASSERT_EQUAL(MAX_QUANTITY, vendingMachine[A4].quantity);
}

void test_restock_invalid_label(void) {
    item chocolate = {"Chocolate", 2.00};
    int result = restock(A20, chocolate, 5);
    
    TEST_ASSERT_EQUAL(5, result); // All items are excess
}

void test_restock_to_empty_slot(void) {
    item newItem = {"New Snack", 3.50};
    vendingMachine[A19].quantity = 0;
    
    int result = restock(A19, newItem, 7);
    
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL_STRING("New Snack", vendingMachine[A19].product.name);
    TEST_ASSERT_EQUAL_FLOAT(3.50, vendingMachine[A19].product.price);
    TEST_ASSERT_EQUAL(7, vendingMachine[A19].quantity);
}

void test_restock_fills_to_max_exactly(void) {
    item snack = {"Snack", 1.00};
    vendingMachine[A5].quantity = 3;
    
    int result = restock(A5, snack, 7);
    
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(MAX_QUANTITY, vendingMachine[A5].quantity);
}

int main(void) {
    UNITY_BEGIN();
    
    // checkLabel tests
    RUN_TEST(test_checkLabel_valid_A0);
    RUN_TEST(test_checkLabel_valid_A5);
    RUN_TEST(test_checkLabel_valid_A19);
    RUN_TEST(test_checkLabel_invalid_A20);
    RUN_TEST(test_checkLabel_invalid_negative);
    
    // checkPrice tests
    RUN_TEST(test_checkPrice_valid_A0);
    RUN_TEST(test_checkPrice_valid_A1);
    RUN_TEST(test_checkPrice_valid_A14);
    RUN_TEST(test_checkPrice_invalid_label);
    
    // checkQuantity tests
    RUN_TEST(test_checkQuantity_valid_A0);
    RUN_TEST(test_checkQuantity_valid_A1);
    RUN_TEST(test_checkQuantity_invalid_label);
    
    // purchase tests
    RUN_TEST(test_purchase_successful);
    RUN_TEST(test_purchase_exact_money);
    RUN_TEST(test_purchase_insufficient_money);
    RUN_TEST(test_purchase_invalid_label);
    RUN_TEST(test_purchase_zero_quantity);
    
    // restock tests
    RUN_TEST(test_restock_normal);
    RUN_TEST(test_restock_exceeds_max);
    RUN_TEST(test_restock_invalid_label);
    RUN_TEST(test_restock_to_empty_slot);
    RUN_TEST(test_restock_fills_to_max_exactly);
    
    return UNITY_END();
}

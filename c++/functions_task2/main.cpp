#include <iostream>
using namespace std;

float getPurchaseAmount();
float computeFinalAmount(float);
void displayReceipt(float, float);

int main() {
  float purchaseAmount, finalAmount;
  char choice;
  int transactions = 0;

  do {
    transactions++; // Count number of transactions

    purchaseAmount = getPurchaseAmount();
    finalAmount = computeFinalAmount(purchaseAmount);
    displayReceipt(purchaseAmount, finalAmount);

    cout << "\nProcess another transaction? (Y/N): ";
    cin >> choice;
  } while (choice == 'Y' || choice == 'y');

  cout << "Transactions Made : " << transactions << endl;

  return 0;
}

float getPurchaseAmount() {
  float amount;

  while (true) { // Add input validation
    cout << "\nEnter total purchase amount: ";
    cin >> amount;

    if (amount >= 0) break;

    cout << "Amount cannot be negative. Try again." << endl;
  }

  return amount;
};

float computeFinalAmount(float amount) {
  if (amount >= 1000)
    return amount * 0.5; // Change discount rate
  else
    return amount;
};

void displayReceipt(float original, float finalAmount) {
  float discount = original - finalAmount;

  cout << "\n--- TRANSACTION RECEIPT ---\n";
  cout << "Original Amount : PHP " << original << endl;
  cout << "Discount        : PHP " << discount << endl;
  cout << "Final Amount    : PHP " << finalAmount << endl;
};

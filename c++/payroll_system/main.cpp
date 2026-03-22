#include <iostream>
using namespace std;

int get_choice();
float compute_gross_pay(int, float);
float compute_net_pay(float, float);
void display_payslip(int, float, float, float, float);

int main() {
  int hours_worked = -1;
  float hourly_rate = -1;
  float gross_pay = -1;
  const float tax_rate = 0.1;
  float net_pay = -1;

  while (true) {
    int choice = get_choice();

    switch (choice) {
      case 1:
        cout << "Hours Worked: ";
        cin >> hours_worked;
        cout << "Hourly Rate: ";
        cin >> hourly_rate;
        gross_pay = -1;
        net_pay = -1;
        break;
      case 2:
        gross_pay = compute_gross_pay(hours_worked, hourly_rate);
        break;
      case 3:
        net_pay = compute_net_pay(gross_pay, tax_rate);
        break;
      case 4:
        display_payslip(hours_worked, hourly_rate, gross_pay, tax_rate, net_pay);
        break;
      case 5:
        return 0;
      default:
        cout << choice << " is not a valid option. Try again." << endl; 
    }
  }

  return 0;
}

int get_choice() {
  int choice;
    cout <<
  "======= PAYROLL MENU =======" << endl <<
  "[1] Enter Employee Data" << endl <<
  "[2] Compute Gross Pay" << endl <<
  "[3] Compute Net Pay" << endl <<
  "[4] Display Payslip" << endl <<
  "[5] Exit" << endl <<
  "============================" << endl <<
  "Enter your choice: ";
  cin >> choice;
  return choice;
}

float compute_gross_pay(int hours_worked, float hourly_rate) {
  if (hours_worked < 0 || hourly_rate < 0) {
    cout << "Please enter employee data first (Option 1)." << endl;
    return -1;
  }
  cout << "Gross Pay computed successfully." << endl;
  return hours_worked * hourly_rate;
}

float compute_net_pay(float gross_pay, float tax_rate) {
  if (gross_pay < 0) {
    cout << "Please compute gross pay first (Option 2)." << endl;
    return -1;
  }
  cout << "Net Pay computed successfully." << endl;
  return gross_pay * (1 - tax_rate);
};

void display_payslip(int hours_worked, float hourly_rate, float gross_pay, float tax_rate, float net_pay) {
  if (net_pay < 0) {
    cout << "Please compute net pay first (Option 3)." << endl;
    return;
  }
  
  cout <<
  "======= PAYSLIP =======" << endl <<
  "Hours Worked: " << hours_worked << endl <<
  "Hourly Rate: " << hourly_rate << endl <<
  "Gross Pay: " << gross_pay << endl <<
  "Tax Rate: " << tax_rate << endl <<
  "Net Pay: " << net_pay << endl <<
  "=======================" << endl;
}

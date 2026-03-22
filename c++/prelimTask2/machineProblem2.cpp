#include <iostream>
using namespace std;

int main()
{
	int highestBalance;
	int lowestBalance;

	int highestBalanceAccount = 1;
	int lowestBalanceAccount = 1;

	for (int currentAccount = 1; currentAccount <= 5; currentAccount++)
	{
		cout << "Account #" << currentAccount << endl;

		int finalBalance;

		cout << "|  Initial Balance: ";
		cin >> finalBalance;

		for (int currentTransaction = 1; currentTransaction <= 4;)
		{
			int transactionType;
			int amount;

			cout << "-  Transaction #" << currentTransaction << endl;
			cout << "|  [0 Deposit] | [1 Withdraw]: ";
			cin >> transactionType;

			if (transactionType != 0 && transactionType != 1)
			{
				// Loop back immediately if entered invalid transactionType
				cout << "|  <!> Invalid transaction type. Try again." << endl;
				continue;
			}

			cout << "|  Enter amount: ₱";
			cin >> amount;

			switch (transactionType)
			{
			case 0: // Deposit
				finalBalance += amount;
				cout << "|  Successfully deposited ₱" << amount << endl;
				break;
			case 1: // Withdraw
				finalBalance -= amount;
				cout << "|  >> Successfully withdrew ₱" << amount << endl;
				break;
			}

			currentTransaction++;
		} // end for (currentTransaction)

		if (currentAccount == 1)
		{
			// Initializes highest and lowest balance
			highestBalance = finalBalance;
			lowestBalance = finalBalance;
		}
		else
		{
			// Checks if highest/lowest balance after account 1
			if (finalBalance > highestBalance)
			{
				highestBalance = finalBalance;
				highestBalanceAccount = currentAccount;
			}

			if (finalBalance < lowestBalance)
			{
				lowestBalance = finalBalance;
				lowestBalanceAccount = currentAccount;
			}
		}

		cout << ">>  Final Balance: ₱" << finalBalance << endl
			 << endl;
	} // end for (currentAccount)

	// If multiple accounts are tied, only the earlier account is considered
	cout << "Account #" << highestBalanceAccount << " has the highest balance with ₱" << highestBalance << endl;
	cout << "Account #" << lowestBalanceAccount << " has the lowest balance with ₱" << lowestBalance << endl;

	return 0;
}

# include <iostream>
# include <iomanip>
using namespace std;

int main()
{
	int kilowatts;
	double cost;
	
	cout << "Enter number of kilowatt hours: ";
	cin >> kilowatts;
	
	if (kilowatts < 100) cost = 10.0 * kilowatts;
	else if (kilowatts < 250) cost = 990 + 50.0 * (kilowatts - 99);
	else cost = 8490 + (kilowatts - 249) * 100.0;
	
	cout << fixed << setprecision(2);
	cout << "Total electric bill is P " << cost << endl;
	return 0;
}

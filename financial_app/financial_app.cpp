#include <iostream>
#include <string>
#include <limits>
#include <vector>

using namespace std;

struct ACCOUNT {
	string name;
	int money;
};

vector<ACCOUNT> accounts;

int inputControl(int min, int max) {
	int input;
	while (true) {
		cin >> input;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Insert a valid action" << endl;
			continue;
		}
		else if (input < min || input > max) {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Insert a valid action" << endl;
			continue;
		}
		else {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return input;
		}
	}
}

void back() {
	cout << endl << "(Press enter to continue)" << endl;
	cin.get();
	system("cls");
	return;
}

int menu() {
	cout << "---------------" << endl;
	cout << " FINANCIAL APP " << endl;
	cout << "---------------" << endl<<endl;
	cout << "1. Manage accounts" << endl;
	cout << "2. Manage transaction" << endl;
	cout << "3. View balance" << endl;
	cout << "4. Transaction history" << endl;
	cout << "5. View stats" << endl;
	cout << "6. Budget and goals" << endl;
	cout << "7. Exit" << endl;
	int choice = inputControl(1, 6);
	return choice;
}

void accounts() {
	cout << "------------" << endl;
	cout << "  ACCOUNTS  " << endl;
	cout << "------------" << endl << endl;
	cout << "1. add account" << endl;
	cout << "2. delete account" << endl;
	cout << "3. back to the menu" << endl;
	int choice = inputControl(1, 3);
	switch (choice) {
	case 1: {
		//add account
		break;
	}
	case 2: {
		//delete account
		break;
	}
	case 3: {
		return;
	}
	}

}

void balance() {
	system("cls");
	cout << "-------------" << endl;
	cout << "   BALANCE   " << endl;
	cout << "-------------" << endl<<endl;
	cout << "1. View all balances" << endl;
	cout << "2. View one account" << endl;
	cout << "3. Back to the menu" << endl;
	int choice = inputControl(1, 4);
	switch (choice) {
	case 1: {
		//all balances
		break;
	}
	case 2: {
		//one balance
	}
	case 3: {
		return;
	}
	}
}

int main() {
	while (true) {
		int choice = menu();
		switch (choice) {
		case 1: {
			accounts();
			break;
		}
		case 2: {
			//transactions()
			break;
		}
		case 3: {
			balance();
			break;
		}
		case 4: {
			//history()
			break;
		}
		case 5: {
			//stats()
			break;
		}
		case 6: {
			//goals()
			break;
		}
		case 7: {
			return 0;
		}
		}
	}
}
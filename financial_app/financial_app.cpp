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
	int choice = inputControl(1, 7);
	return choice;
}

void servers() {
	system("cls");
	while (true) {
		cout << "------------" << endl;
		cout << "  ACCOUNTS  " << endl;
		cout << "------------" << endl << endl;
		cout << "1. add account" << endl;
		cout << "2. delete account" << endl;
		cout << "3. back to the menu" << endl;
		int choice = inputControl(1, 3);
		switch (choice) {
		case 1: {
			system("cls");
			ACCOUNT a;
			cout << "Insert the name(or 0 to exit): ";
			getline(cin, a.name);
			if (a.name == "0") {
				system("cls");
				break;
			}
			cout << "Insert the balance: ";
			a.money = inputControl(0, 1000000);
			accounts.push_back(a);
			cout << endl << "Account added succesfully";
			back();
			break;
		}
		case 2: {
			system("cls");
			if (accounts.empty()) {
				cout << "No accounts to delete" << endl;
				back();
				break;
			}
			cout << "What account you want to delete?(or 0 to exit)" << endl;
			string name;
			while (true) {
				for (int i = 0;i < accounts.size();i++) {
					cout << accounts[i].name << " | ";
				}
				cout << endl;
				getline(cin, name);
				if (name == "0") {
					break;
				}
				bool found = false;
				for (int i = 0;i < accounts.size();i++) {
					if (name == accounts[i].name) {
						found = true;
						accounts.erase(accounts.begin() + i);
					}
				}
				if (!found) {
					continue;
				}
				break;
			}
			if (name == "0") {
				system("cls");
				break;
			}
			cout << endl<<"Account deleted successfully";
			back();
			break;
		}
		case 3: {
			system("cls");
			return;
		}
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
			servers();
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
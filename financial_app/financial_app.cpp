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
			while (true) {
				bool used = false;
				cout << "Insert the name(or 0 to exit): ";
				getline(cin, a.name);
				for (int i = 0;i < accounts.size();i++) {
					if (a.name == accounts[i].name) {
						cout << "Name already in use" << endl;
						used = true;
					}
				}
				if (used) {
					continue;
				}
				break;
			}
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
			cout << "What account you want to delete?" << endl<<endl;
			string name;
			for (int i = 1;i <= accounts.size();i++) {
				cout << i <<". "<< accounts[i-1].name <<endl;
			}
			cout << "0. Exit" << endl;
			int p = inputControl(0, accounts.size());
			if (p == 0) {
				system("cls");
				break;
			}
			accounts.erase(accounts.begin() + (p-1));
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

void transactions() {
	while (true) {
		system("cls");
		cout << "--------------" << endl;
		cout << " TRANSACTIONS " << endl;
		cout << "--------------" << endl << endl;
		cout << "1. Income     " << endl;
		cout << "2. Expense    " << endl;
		cout << "3. Transfer between accounts" << endl;
		cout << "4. Back to the menu" << endl;
		int choice = inputControl(1, 4);
		switch (choice) {
		case 1: {
			system("cls");
			if (accounts.empty()) {
				cout << "Add an account first";
				back();
				break;
			}
			cout << "Which account you want to add the income?" << endl<<endl;
			for (int i = 0;i < accounts.size();i++) {
				cout << (i+1) << ". " << accounts[i].name << " ("<<accounts[i].money<<"$)" << endl;
			}
			cout << "0. Exit" << endl;;
			int p = inputControl(0, accounts.size());
			if (p == 0) {
				system("cls");
				break;
			}
			cout << endl << "Insert the income: ";
			int income = inputControl(0, 100000000);
			accounts[p - 1].money += income;
			cout <<endl<< "Income added succesfully";
			if (accounts[p - 1].money < 0) {
				cout << endl << "You are in debt of " << (0 - accounts[p - 1].money) << "$" << endl;
			}
			back();
			break;
		}
		case 2: {
			system("cls");
			if (accounts.empty()) {
				cout << "Add an account first";
				back();
				break;
			}
			cout << "Which account you want to subtract the expense?" << endl << endl;
			for (int i = 0;i < accounts.size();i++) {
				cout << (i + 1) << ". " << accounts[i].name << " (" << accounts[i].money << "$)" << endl;
			}
			cout << "0. Exit" << endl;
			int p = inputControl(0, accounts.size());
			if (p == 0) {
				system("cls");
				break;
			}
			cout << endl << "Insert the expense: ";
			int expense = inputControl(0, 1000000);
			accounts[p - 1].money -= expense;
			cout << endl << "expense subtract succesfully";
			if (accounts[p - 1].money < 0) {
				cout <<endl << "You are in debt of " << (0 - accounts[p - 1].money) << "$" << endl;
			}
			back();
			break;
		}
		case 3: {
			system("cls");
			int firstAccount;
			int secondAccount;
			int amount;
			bool exit = false;
			while (true) {
				if (accounts.size() < 2) {
					cout << "Add at least two accounts first";
					back();
					exit = true;
					break;
				}
				cout << "From which account you want to trasfer the money?" << endl << endl;
				for (int i = 0;i < accounts.size();i++) {
					cout << (i + 1) << ". " << accounts[i].name << endl;
				}
				cout << "0. Exit" << endl;
				int p = inputControl(0, accounts.size());
				if (p == 0) {
					system("cls");
					exit = true;
					break;
				}
				firstAccount = p - 1;
				if (accounts[firstAccount].money < 0) {
					cout << "You can't transfer money from an account in debit" << endl;
					continue;
				}
				if (accounts[firstAccount].money == 0) {
					cout << "You can't transfer money from an empty account" << endl;
					continue;
				}
				break;
			}
			if (exit) {
				break;
			}
			cout << "To which account you want to tranfer the money?" << endl << endl;
			int a = 1;
			for (int i = 0;i < accounts.size();i++) {
				if (i != firstAccount) {
					cout << a << ". " << accounts[i].name << endl;
					a++;
				}
			}
			cout << "0. Exit" << endl;
			int p = inputControl(0, accounts.size() - 1);
			if (p == 0) {
				system("cls");
				break;
			}
			if (p - 1 < firstAccount) {
				secondAccount = p - 1;
			}
			else {
				secondAccount = p;
			}
			while (true) {
				cout << "How much you want to transfer?" << endl;
				amount = inputControl(0, 10000000);
				if (amount > accounts[firstAccount].money) {
					cout << "There aren't enough money to transfer" << endl;
					continue;
				}
				break;
			}
			accounts[firstAccount].money -= amount;
			accounts[secondAccount].money += amount;
			cout << endl << "Transerred the money succesfully";
			back();
			break;
		}
		case 4: {
			system("cls");
			return;
		}
		}
	}
}

void balance() {
	system("cls");
	while (true) {
		cout << "-------------" << endl;
		cout << "   BALANCE   " << endl;
		cout << "-------------" << endl << endl;
		cout << "1. View all balances" << endl;
		cout << "2. View one account" << endl;
		cout << "3. Back to the menu" << endl;
		int choice = inputControl(1, 3);
		switch (choice) {
		case 1: {
			system("cls");
			if (accounts.empty()) {
				cout << "Add an account first" << endl;
				back();
				break;
			}
			cout << "--------------------" << endl;
			cout << "    ALL BALANCES    " << endl;
			cout << "--------------------" << endl << endl;

			for (int i = 0;i < accounts.size();i++) {
				cout << " " << accounts[i].name << ": " << accounts[i].money << "$";
				if (accounts[i].money < 0) {
					cout << " [debt]";
				}
				cout << endl;
			}
			back();
			break;
		}
		case 2: {
			system("cls");
			if (accounts.empty()) {
				cout << "Add an account first" << endl;
				back();
				break;
			}
			cout << "What account do you want to see?" << endl;
			for (int i = 0;i < accounts.size();i++) {
				cout << i + 1 << ". " << accounts[i].name << endl;
			}
			cout << "0. Exit" << endl;
			int p = inputControl(0, accounts.size());
			if (p == 0) {
				system("cls");
				break;
			}
			system("cls");
			cout << "-----------------" << endl;
			cout << " ACCOUNT DETAILS " << endl;
			cout << "-----------------" << endl << endl;
			cout << " Name:    " << accounts[p - 1].name << endl;
			cout << " Balance: " << accounts[p - 1].money <<"$"<< endl;
			cout << " Status:  ";
			if (accounts[p - 1].money < 0) {
				cout << "in debt" << endl;
			}
			else {
				cout << "active" << endl;
			}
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
   
int main() {
	while (true) {
		int choice = menu();
		switch (choice) {
		case 1: {
			servers();
			break;
		}
		case 2: {
			transactions();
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
#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>

using namespace std;

struct ACCOUNT {
	string name;
	int money;
};
struct TRANSACTION {
	string type;
	int amount;
	string category;
	string account;
	string toAccount;
	string date;
};
struct BUDGET {
	string category;
	int limit;
};
struct GOAL {
	string name;
	int final;
	int accumulated = 0;
};
struct DEBT {
	string name;
	string person;
	int amount;
	string type;
};

vector<ACCOUNT> accounts;
vector<TRANSACTION> tra;
vector<string> categoriesI;
vector<string> categoriesE;
vector<BUDGET> budgets;
vector<GOAL> goals;
vector<DEBT> debts;

const string a = "accounts.txt";
const string t = "transactions.txt";
const string c = "categories.txt";
const string b = "budgets.txt";
const string g = "goals.txt";
const string d = "debts.txt";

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

string currentDay() {
	string year;
	string month;
	string day;

	time_t current = time(0);
	tm tm;
	localtime_s(&tm, &current);

	year = to_string(1900 + tm.tm_year);
	month = to_string(1 + tm.tm_mon);
	day = to_string(tm.tm_mday);
	if (month.length() == 1) {
		month = "0" + month;
	}
	if (day.length() == 1) {
		day = "0" + day;
	}
	return year + "/" + month + "/" + day;
}

void saveAccounts() {
	ofstream file(a);
	if (!file.is_open()) {
		cout << "Unable to open the file" << endl;
		return;
	}

	for (int i = 0;i < accounts.size();i++) {
		file << accounts[i].name << ";" << accounts[i].money << ";" << endl;
	}
	file.close();
}

void loadAccounts() {
	ifstream file(a);
	if (!file.is_open()) {
		cout << "Unable to open the file" << endl;
		return;
	}

	string line;
	int i = 0;
	while (getline(file,line)) {
		if (line.empty()) continue;
		stringstream ss(line);
		string name;
		string balance;
		ACCOUNT p;
		getline(ss, name, ';');
		p.name = name;
		getline(ss, balance, ';');
		p.money = stoi(balance);
		i++;
		accounts.push_back(p);
	}
	file.close();
}

void saveTransactions() {
	ofstream file(t);
	if (!file.is_open()) {
		cout << "Unable to open the file" << endl;
		return;
	}
	for (int i = 0;i < tra.size();i++) {
		file << tra[i].type << ";" << tra[i].amount << ";" << tra[i].category << ";" << tra[i].account << ";" << tra[i].toAccount << ";" << tra[i].date << ";"<<endl;
	}
	file.close();
}

void loadTransactions(){
	ifstream file(t);
	if (!file.is_open()) {
		cout << "Unable to open file" << endl;
		return;
	}
	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;
		stringstream ss(line);
		string type;
		string amount;
		string category;
		string account;
		string toAccount;
		string date;
		TRANSACTION p;
		getline(ss, type, ';');
		p.type = type;
		getline(ss, amount, ';');
		p.amount = stoi(amount);
		getline(ss, category, ';');
		p.category = category;
		getline(ss, account, ';');
		p.account = account;
		getline(ss, toAccount, ';');
		p.toAccount = toAccount;
		getline(ss, date, ';');
		p.date = date;
		tra.push_back(p);
	}
	file.close();
}

void saveCategories() {
	ofstream file(c);
	if (!file.is_open()) {
		cout << "Unable to open the file";
		return;
	}
	for (int i = 0;i < categoriesI.size();i++) {
		file << categoriesI[i] << ";";
	}
	file << endl;
	for (int i = 0;i < categoriesE.size();i++) {
		file << categoriesE[i] << ";";
	}
	file << endl;
	file.close();
}

void loadCategories() {
	ifstream file(c);
	if (!file.is_open()) {
		cout << "Unable to open the file";
		return;
	}
	string line;
	if (getline(file, line)) {
		stringstream ss(line);
		string category;
		while (getline(ss, category,';') && !category.empty()){
			categoriesI.push_back(category);
		}
	}
	if (getline(file, line)) {
		stringstream ss(line);
		string category;
		while (getline(ss, category, ';') && !category.empty()) {
			categoriesE.push_back(category);
		}
	}
	file.close();
}

void saveBudgets() {
	ofstream file(b);
	if (!file.is_open()) {
		cout << "Unable to open file"<<endl;
		return;
	}
	for (int i = 0;i < budgets.size();i++) {
		file << budgets[i].category << ";" << budgets[i].limit << ";"<<endl;
	}

	file.close();
}

void loadBudgets() {
	ifstream file(b);
	if (!file.is_open()) {
		cout << "Unable to open file" << endl;
		return;
	}
	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;
		stringstream ss(line);
		string category;
		string limit;
		getline(ss, category, ';');
		getline(ss, limit, ';');
		BUDGET b;
		b.category = category;
		b.limit = stoi(limit);
		budgets.push_back(b);
	}

	file.close();
}

void saveGoals() {
	ofstream file(g);
	if (!file.is_open()) {
		cout << "Unable to open the file" << endl;
		return;
	}
	for (int i = 0;i < goals.size();i++) {
		file << goals[i].name << ";" << goals[i].final << ";" << goals[i].accumulated << ";" << endl;
	}
	file.close();
}

void loadGoals() {
	ifstream file(g);
	if (!file.is_open()) {
		cout << "Unable to open the file" << endl;
		return;
	}

	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;
		stringstream ss(line);
		string name;
		string limit;
		string accumulated;
		getline(ss, name, ';');
		getline(ss, limit, ';');
		getline(ss, accumulated, ';');
		GOAL g;
		g.name = name;
		g.final = stoi(limit);
		g.accumulated = stoi(accumulated);
		goals.push_back(g);
	}
	file.close();
}

void saveDebts() {
	ofstream file(d);
	if (!file.is_open()) {
		cout << "Unable to open the file" << endl;
		return;
	}
	for (int i = 0; i < debts.size();i++) {
		file << debts[i].name << ";" << debts[i].person << ";" <<debts[i].type << ";" << debts[i].amount << ";" << endl;
	}
	file.close();
}

void loadDebts() {
	ifstream file(d);
	if (!file.is_open()) {
		cout << "Unable to open the file" << endl;
		return;
	}

	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;
		stringstream ss(line);
		string name;
		string pearson;
		string type;
		string amount;
		getline(ss, name, ';');
		getline(ss, pearson, ';');
		getline(ss, type, ';');
		getline(ss, amount, ';');
		DEBT d;
		d.name = name;
		d.person = pearson;
		d.type = type;
		d.amount = stoi(amount);
		debts.push_back(d);
	}
	file.close();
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
	cout << "7. Debt and split bills" << endl;
	cout << "8. Exit" << endl;
	int choice = inputControl(1, 8);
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
			saveAccounts();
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
			saveAccounts();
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
			cout << "---------------" << endl;
			cout << "     INCOME    " << endl;
			cout << "---------------" << endl << endl;
			TRANSACTION n;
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
			n.account = accounts[p - 1].name;
			n.toAccount = "";
			n.type = "income";
			n.date = currentDay();
			cout << endl << "Insert the income: ";
			int income = inputControl(0, 100000000);
			n.amount = income;
			accounts[p - 1].money += income;
			if (categoriesI.empty()) {
				cout << "Add a category of income: ";
				string h;
				getline(cin, h);
				categoriesI.push_back(h);
				n.category = h;
			}
			else {
				cout << endl << "Select the category: "<<endl;
				for (int i = 0;i < categoriesI.size();i++) {
					cout << i + 1 << ". " << categoriesI[i] << endl;
				}
				int b = categoriesI.size() + 1;
				cout << b << ". Add new category" << endl;
				int c = inputControl(1,b);
				if (c != b) {
					n.category = categoriesI[c - 1];
				}
				else {
					cout << "Add the new category: ";
					string h;
					getline(cin, h);
					categoriesI.push_back(h);
					n.category = h;
				}
			}
			saveCategories();
			saveAccounts();
			cout <<endl<< "Income added succesfully";
			if (accounts[p - 1].money < 0) {
				cout << endl << "You are in debt of " << (0 - accounts[p - 1].money) << "$" << endl;
			}
			tra.push_back(n);
			saveTransactions();
			back();
			break;
		}
		case 2: {
			system("cls");
			cout << "----------------" << endl;
			cout << "     EXPENSE    " << endl;
			cout << "----------------" << endl << endl;
			TRANSACTION n;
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
			n.account = accounts[p - 1].name;
			n.toAccount = "";
			n.type = "expense";
			n.date = currentDay();
			cout << endl << "Insert the expense: ";
			int expense = inputControl(0, 1000000);
			n.amount = expense;
			accounts[p - 1].money -= expense;
			if (categoriesE.empty()) {
				cout << "Add a category of expense: ";
				string h;
				getline(cin, h);
				categoriesE.push_back(h);
				n.category = h;
			}
			else {
				cout << endl << "Select the category: "<<endl;
				for (int i = 0;i < categoriesE.size();i++) {
					cout << i + 1 << ". " << categoriesE[i] << endl;
				}
				int b = categoriesE.size() + 1;
				cout << b << ". Add new category" << endl;
				int c = inputControl(1, b);
				if (c != b) {
					n.category = categoriesE[c - 1];
				}
				else {
					cout << "Add the new category: ";
					string h;
					getline(cin, h);
					categoriesE.push_back(h);
					n.category = h;
				}
			}
			tra.push_back(n);
			saveCategories();
			saveAccounts();
			saveTransactions();
			cout << endl << "expense subtract succesfully";
			if (accounts[p - 1].money < 0) {
				cout <<endl << "You are in debt of " << (0 - accounts[p - 1].money) << "$" << endl;
			}
			back();
			break;
		}
		case 3: {
			system("cls");
			cout << "-----------------" << endl;
			cout << "     TRANSFER    " << endl;
			cout << "-----------------" << endl << endl;
			int firstAccount;
			int secondAccount;
			int amount;
			bool exit = false;
			TRANSACTION n;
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
			n.account = accounts[firstAccount].name;
			n.toAccount = accounts[secondAccount].name;
			n.type = "transfer";
			n.amount = amount;
			n.date = currentDay();
			n.category = "";
			tra.push_back(n);
			saveTransactions();
			saveAccounts();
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
   
void history() {
	while (true) {
		system("cls");
		cout << "---------------------" << endl;
		cout << " TRANSACTION HISTORY " << endl;
		cout << "---------------------" << endl << endl;
		cout << "1. View recent transactions(last 10)" << endl;
		cout << "2. View all transactions" << endl;
		cout << "3. Filter by account" << endl;
		cout << "4. Filter by category" << endl;
		cout << "5. Filter by month/year" << endl;
		cout << "6. Exit" << endl;
		int choice = inputControl(1, 6);
		if (choice == 6) {
			system("cls");
			return;
		}
		switch (choice) {
		case 1: {
			system("cls");
			cout << "---------------------------" << endl;
			cout << " LAST 10 DAYS TRANSACTIONS " << endl;
			cout << "---------------------------" << endl << endl;
			if (tra.size() <= 0) {
				cout << "No transaction saved yet";
				back();
				break;
			}
			int s = 10;
			if (tra.size() < 10) {
				s = tra.size();
			}
			for (int i = (tra.size() - 1);i >= tra.size() - s;i--) {
				cout << " " << tra[i].date << "  " << tra[i].type;
				if (tra[i].type == "expense") {
					cout << "   " << tra[i].account;
					cout << "  " << tra[i].category;
				}	
				else if (tra[i].type == "transfer") {
					cout << "  " << tra[i].account;
					cout << "  " << tra[i].toAccount;
				}
				else {
					cout <<"    " << tra[i].account;
					cout << "  " << tra[i].category;
				}
				cout << "  " << tra[i].amount << endl;
			}
			back();
			break;
		}
		case 2: {
			system("cls");
			cout << "------------------" << endl;
			cout << " ALL TRANSACTIONS " << endl;
			cout << "------------------" << endl << endl;
			if (tra.size() <= 0) {
				cout << "No transaction saved yet";
				back();
				break;
			}
			for (int i = 0;i < tra.size();i++) {
				cout << " " << tra[i].date << "  " << tra[i].type;
				if (tra[i].type == "expense") {
					cout << "   " << tra[i].account;
					cout << "  " << tra[i].category;
				}
				else if (tra[i].type == "transfer") {
					cout << "  " << tra[i].account;
					cout << "  " << tra[i].toAccount;
				}
				else {
					cout << "    " << tra[i].account;
					cout << "  " << tra[i].category;
				}
				cout << "  " << tra[i].amount << endl;
			}
			back();
			break;
		}
		case 3: {
			system("cls");
			cout << "-------------------" << endl;
			cout << " FILTER BY ACCOUNT " << endl;
			cout << "-------------------" << endl << endl;
			if (accounts.size() <= 0) {
				cout << "Add an account first";
				back();
				break;
			}
			if (tra.size() <= 0) {
				cout << "No transaction saved yet" << endl;
				back();
				break;
			}
			for (int i = 0;i < accounts.size();i++) {
				cout << i + 1 << ". " << accounts[i].name << endl;
			}
			cout << "0. Exit"<<endl;
			int p = (inputControl(0, accounts.size()) - 1);
			if (p == -1) {
				system("cls");
				break;
			}
			system("cls");
			cout << "----------------------" << endl;
			cout << "       " << accounts[p].name << endl;
			cout << "----------------------" << endl << endl;

			for (int i = 0; i < tra.size(); i++) {
				if (tra[i].account == accounts[p].name) {
					cout << " " << tra[i].date << "  " << tra[i].type;
					if (tra[i].type == "expense") {
						cout << "       " << tra[i].category;
					}
					else if (tra[i].type == "transfer") {
						cout << "  to  " << tra[i].toAccount;
					}
					else {
						cout << "        "<<tra[i].category;
					}
					cout << "  " << tra[i].amount << endl;
				}
			}
			back();
			break;
		}
		case 4: {
			while (true) {
				system("cls");
				cout << "------------------- " << endl;
				cout << " FILTER BY CATEGORY " << endl;
				cout << "------------------- " << endl << endl;
				if (tra.size() <= 0) {
					cout << "No transaction saved yet";
					back();
					break;
				}
				cout << "1. Income" << endl;
				cout << "2. Expense" << endl;
				cout << "3. transfer" << endl;
				cout << "4. Exit" << endl;
				int p = inputControl(1, 4);
				if (p == 4) {
					system("cls");
					break;
				}
				switch (p) {
				case 1: {
					system("cls");
					cout << "-------------" << endl;
					cout << "   INCOMES   " << endl;
					cout << "-------------" << endl << endl;
					for (int i = 0;i < tra.size();i++) {
						if (tra[i].type == "income") {
							cout << " " << tra[i].date;
							cout << "  " << tra[i].account;
							cout << "  " << tra[i].category;
							cout << "  " << tra[i].amount << endl;
						}
					}
					back();
					break;
				}
				case 2: {
					system("cls");
					cout << "-------------" << endl;
					cout << "   EXPENSES  " << endl;
					cout << "-------------" << endl << endl;
					for (int i = 0;i < tra.size();i++) {
						if (tra[i].type == "expense") {
							cout << " " << tra[i].date;
							cout << "  " << tra[i].account;
							cout << "  " << tra[i].category;
							cout << "  " << tra[i].amount << endl;
						}
					}
					back();
					break;
				}
				case 3: {
					system("cls");
					cout << "-------------" << endl;
					cout << "  TRANSFERS  " << endl;
					cout << "-------------" << endl << endl;
					for (int i = 0;i < tra.size();i++) {
						if (tra[i].type == "transfer") {
							cout << " " << tra[i].date;
							cout << "  " << tra[i].account;
							cout << "  to  " << tra[i].toAccount;
							cout << "  " << tra[i].amount << endl;
						}
					}
					back();
					break;
				}
				}
			}
			break;
		}
		case 5: {
			system("cls");
			cout << "----------------------" << endl;
			cout << " FILTER BY YEAR/MONTH " << endl;
			cout << "----------------------" << endl << endl;
			if (tra.size() <= 0) {
				cout << "No transaction saved yet" << endl;
				back();
				break;
			}
			cout << "Year: ";
			int year = inputControl(1900, 3000);
			cout << "Month: ";
			int month = inputControl(1, 12);
			string y = to_string(year);
			string m = to_string(month);
			if (m.length() <= 1) {
				m.insert(0, 1, '0');
			}
			system("cls");
			cout << "----------------------" << endl;
			cout << " FILTER BY YEAR/MONTH " << endl;
			cout << "----------------------" << endl << endl;
			string date = y + "/" + m;
			bool found = false;
			for (int i = 0;i < tra.size();i++) {
				if (tra[i].date.substr(0, 7) == date) {
					cout << " " << tra[i].date;
					cout << "  " << tra[i].account;
					if (tra[i].type == "income") {
						cout << "  " << tra[i].type;
						cout << "        " << tra[i].category;
					}
					else if (tra[i].type == "expense") {
						cout << "  " << tra[i].type;
						cout << "       " << tra[i].category;
					}
					else if (tra[i].type == "transfer") {
						cout << "  " << tra[i].type;
						cout << "  to  " << tra[i].toAccount;

					}
					cout << "  " << tra[i].amount << endl;
					found = true;
				}
			}
			if (!found) {
				cout << "No transaction saved for this month" << endl;
			}
			back();
			break;
		}
		}
	}
}

void stats() {
	while (true) {
		system("cls");
		cout << "-----------" << endl;
		cout << "   STATS   " << endl;
		cout << "-----------" << endl << endl;
		cout << "1. General/Monthly summary" << endl;
		cout << "2. Spending by category" << endl;
		cout << "3. Top 5 largest spending" << endl;
		cout << "4. Exit" << endl;
		int choice = inputControl(1, 4);
		if (choice == 4) {
			system("cls");
			return;
		}
		switch (choice) {
		case 1:{
			system("cls");
			cout << "-----------" << endl;
			cout << "  SUMMARY  " << endl;
			cout << "-----------" << endl << endl;
			cout << "1. Month summary" << endl;
			cout << "2. General summary" << endl;
			cout << "3. Back" << endl;
			int p = inputControl(1, 3);
			if (p == 3) {
				system("cls");
				break;
			}
			switch (p) {
			case 1: {
				system("cls");
				cout << "-----------------" << endl;
				cout << "  MONTH SUMMARY  " << endl;
				cout << "-----------------" << endl << endl;
				if (accounts.empty()) {
					cout << "Add an account first" << endl;
					back();
					return;
				}
				if (tra.size() <= 0) {
					cout << "No transaction saved yet" << endl;
					back();
					break;
				}
				cout << "What account do you want to see?" << endl;
				for (int i = 0;i < accounts.size();i++) {
					cout << i + 1 << ". " << accounts[i].name << endl;
				}
				cout << "0. Exit" << endl;
				int p = (inputControl(0, accounts.size()) - 1);
				if (p == -1) {
					system("cls");
					break;
				}
				string month = currentDay().substr(5,2);
				int totIncome = 0;
				int totExpense = 0;
				int tot = 0;
				for (int i = 0;i < tra.size();i++) {
					if (tra[i].account == accounts[p].name) {
						if (month == tra[i].date.substr(5, 2)) {
							if (tra[i].type == "transfer") {
								continue;
							}
							else if (tra[i].type == "income") {
								totIncome += tra[i].amount;
								tot += tra[i].amount;
							}
							else if (tra[i].type == "expense") {
								totExpense += tra[i].amount;
								tot -= tra[i].amount;
							}
						}
					}
				}
				cout << " Total incomes:  " << totIncome << endl;
				cout << " Total expenses: " << totExpense << endl;
				cout << " Net savings:    " << tot<<endl;
				
				back();
				break;
			}
			case 2: {
				system("cls");
				cout << "-------------------" << endl;
				cout << "  GENERAL SUMMARY  " << endl;
				cout << "-------------------" << endl << endl;
				if (accounts.empty()) {
					cout << "Add an account first" << endl;
					back();
					return;
				}
				if (tra.size() <= 0) {
					cout << "No transaction saved yet" << endl;
					back();
					break;
				}
				cout << "What account do you want to see?" << endl;
				for (int i = 0;i < accounts.size();i++) {
					cout << i + 1 << ". " << accounts[i].name << endl;
				}
				cout << "0. Exit" << endl;
				int p = (inputControl(0, accounts.size()) - 1);
				if (p == -1) {
					system("cls");
					break;
				}
				int totIncome = 0;
				int totExpense = 0;
				int tot = 0;
				system("cls");
				cout << "-------------------" << endl;
				cout << "  GENERAL SUMMARY  " << endl;
				cout << "-------------------" << endl << endl;
				for (int i = 0;i < tra.size();i++) {
					if (tra[i].account == accounts[p].name) {
						if (tra[i].type == "transfer") {
							continue;
						}
						else if (tra[i].type == "income") {
							totIncome += tra[i].amount;
							tot += tra[i].amount;
						}
						else if (tra[i].type == "expense") {
							totExpense += tra[i].amount;
							tot -= tra[i].amount;
						}
					}
				}
				cout << " Total incomes:  " << totIncome << endl;
				cout << " Total expenses: " << totExpense<<endl;
				cout << " Net savings:    " << tot << endl;
				
				back();
				break;
			}
			}
			break;
		}
		case 2: {
			system("cls");
			cout << "----------------------" << endl;
			cout << " SPENDING BY CATEGORY " << endl;
			cout << "----------------------" << endl << endl;
			if (categoriesE.empty()) {
				cout << "Add a category first" << endl;
				back();
				return;
			}
			if (accounts.empty()) {
				cout << "Add anaccount first";
				back();
				return;
			}
			cout << "Which account you want to see?" << endl;
			for (int i = 0;i < accounts.size();i++) {
				cout << i + 1 << ". " << accounts[i].name << endl;
			}
			cout << "0. Exit" << endl;
			int p = (inputControl(0, accounts.size()) - 1);
			if (p == -1) {
				system("cls");
				break;
			}
			if (tra.empty()) {
				cout << "No transactions saved yet";
				back();
				return;
			}
			system("cls");
			cout << "----------------------" << endl;
			cout << " SPENDING BY CATEGORY " << endl;
			cout << "----------------------" << endl << endl;
			vector <pair<string, int>> names;
			int tot = 0;
			for (int i = 0;i < tra.size();i++) {
				if (tra[i].account == accounts[p].name && tra[i].type == "expense") {
					bool found = false;
					tot += tra[i].amount;
					for (int j = 0;j < names.size();j++) {
						if (names[j].first == tra[i].category) {
							names[j].second += tra[i].amount;
							found = true;
						}
					}
					if (!found) {
						names.push_back({ tra[i].category,tra[i].amount});
					}
				}
			}
			for (int i = 0;i < names.size();i++) {
				double perc = ((double)names[i].second * 100) / tot;
				cout << " " << names[i].first << ": " << names[i].second << " | " << fixed << setprecision(1) << perc << "%"<< endl;
			}
			back();
			break;
		}
		case 3: {
			system("cls");
			cout << "--------------------" << endl;
			cout << " 5 LARGEST SPENDING " << endl;
			cout << "--------------------" << endl << endl;
			vector <TRANSACTION> t;
			if (tra.empty()) {
				cout << "No transactions saved yet" << endl;
				back();
				return;
			}
			if (accounts.empty()) {
				cout << "Add an account first" << endl;
				back();
				return;
			}
			for (int i = 0;i < tra.size();i++) {
				if (tra[i].type == "expense") {
					t.push_back(tra[i]);
				}
			}
			for (int i = 0; i < t.size();i++) {
				for (int j = 0; j < t.size();j++) {
					if (t[j].amount < t[i].amount) {
						TRANSACTION m;
						m = t[j];
						t[j] = t[i];
						t[i] = m;
					}
				}
			}
			for (int i = 0;i < 5;i++) {
				cout << " " << t[i].date;
				cout << "  " << t[i].account;
				cout << "  " << t[i].category;
				cout << "  " << t[i].amount << endl;
			}
			back();
			break;
		}
		}
	}
}

void bag() {
	while (true) {
		system("cls");
		cout << "------------------" << endl;
		cout << " BUDGET AND GOALS " << endl;
		cout << "------------------" << endl << endl;
		cout << "1. Budget status" << endl;
		cout << "2. Set/update budget" << endl;
		cout << "3. View goals" << endl;
		cout << "4. Add goal" << endl;
		cout << "5. Contribute to goal" << endl;
		cout << "6. Exit" << endl;
		int choice = inputControl(1, 6);
		if (choice == 6) {
			system("cls");
			break;
		}
		switch (choice) {
		case 1: {
			system("cls");
			cout << "--------------" << endl;
			cout << "    BUDGET    " << endl;
			cout << "--------------" << endl << endl;

			string month = currentDay().substr(5, 2);

			if (budgets.empty()) {
				cout << "Set the budget first";
				back();
				break;
			}
			cout << "category  |  limit  |  spent  |  reamin" << endl<<endl<<endl;
			for (int i = 0;i < budgets.size();i++) {
				cout << budgets[i].category<<" : "<<budgets[i].limit<<"$" << " | ";
				int spent = 0;
				for (int j = 0;j < tra.size();j++) {
					if (tra[j].category == budgets[i].category && tra[j].type == "expense" && tra[j].date.substr(5,2) == month) {
						spent += tra[j].amount;
					}
				}
				cout << spent << "$" << " | " << budgets[i].limit - spent << "$";
				if ((budgets[i].limit - spent)< 0) {
					cout << "   You went over budget" << endl;
				}
				else {
					cout << endl;
				}
			}
			back();
			break;
		}
		case 2: {
			system("cls");
			cout << "-------------------" << endl;
			cout << " SET/UPDATE BUDGET " << endl;
			cout << "-------------------" << endl << endl;
			int set;
			if (!budgets.empty()) {
				cout << "1. Add budget" << endl;
				cout << "2. Modify budget" << endl;
				cout << "3. Exit" << endl;
				set = inputControl(1, 3);
				if (set == 3) {
					system("cls");
					break;
				}
			}
			else {
				set = 1;
			}
			if(set == 1){
				system("cls");
				cout << "-------------------" << endl;
				cout << "     ADD BUDGET    " << endl;
				cout << "-------------------" << endl << endl;
				if (categoriesE.empty()) {
					cout << "Add a category first";
					back();
					break;
				}
				bool out = false;
				int p;
				while (true) {
					cout << "For what category you want to set the budget" << endl;
					for (int i = 0;i < categoriesE.size();i++) {
						cout << i + 1 << ". " << categoriesE[i] << endl;
					}
					cout << "0. back" << endl;
					p = inputControl(0, categoriesE.size()) - 1;
					if (p == -1) {
						system("cls");
						out = true;
						break;
					}
					bool found = false;
					for (int i = 0;i < budgets.size();i++) {
						if (budgets[i].category == categoriesE[p]) {
							found = true;
							break;
						}
					}
					if (!found) {
						break;
					}
					else {
						cout << "Category already in use" << endl;
						back();
						cout << "-------------------" << endl;
						cout << "     ADD BUDGET    " << endl;
						cout << "-------------------" << endl << endl;
						continue;
					}
				}
				if (out) {
					break;
				}
				BUDGET b;
				b.category = categoriesE[p];
				cout << endl << "What's the monthly budget for this category?" << endl;
				int l = inputControl(0, 10000000);
				b.limit = l;
				budgets.push_back(b);
				saveBudgets();
				cout << endl <<"Budget setted up succesfully";
				back();
				break;
			}
			else if (set == 2) {
				system("cls");
				cout << "-------------------" << endl;
				cout << "   UPDATE BUDGET   " << endl;
				cout << "-------------------" << endl << endl;
				cout << "Which budget you want to modify?" << endl;
				for (int i = 0;i < budgets.size(); i++) {
					cout << i + 1 << ". " << budgets[i].category << endl;
				}
				cout << "0. Back" << endl;
				int p = inputControl(0, budgets.size()) - 1;
				if (p == -1) {
					system("cls");
					break;
				}
				system("cls");
				cout << "-------------------" << endl;
				cout << "   UPDATE BUDGET   " << endl;
				cout << "-------------------" << endl << endl;
				cout << "What's the new limit(0 to delete budget)" << endl;
				cout << "Previously: " << budgets[p].limit << "$"<<endl;
				int l = inputControl(0, 10000000);
				if (l == 0) {
					budgets.erase(budgets.begin() + p);
					saveBudgets();
					cout << "Budget updated succcesfully";
					back();
					break;
				}
				budgets[p].limit = l;
				saveBudgets();
				cout << "Budget updated succcesfully";
				back();
				break;
			}
			break;
		}
		case 3: {
			system("cls");
			cout << "--------------" << endl;
			cout << "     GOALS    " << endl;
			cout << "--------------" << endl<<endl;
			if (goals.empty()) {
				cout << "Add a goal first";
				back();
				break;
			}
			for (int i = 0;i < goals.size();i++) {
				cout << goals[i].name << " | " << goals[i].final<<"$" << " | " << goals[i].accumulated<<"$" << " | " << (goals[i].accumulated * 100) / goals[i].final << "%" << endl;
			}
			back();
			break;
		}
		case 4: {
			string name;
			while (true) {
				system("cls");
				cout << "---------------" << endl;
				cout << "    ADD GOAL   " << endl;
				cout << "---------------" << endl << endl;
				cout << "Insert the name of the goal" << endl;
				getline(cin, name);
				bool found = false;
				for (int i = 0; i < goals.size();i++) {
					if (name == goals[i].name) {
						cout << endl << "Name already in use";
						back();
						found = true;
						break;
					}
				}
				if (found) continue;
				else break;
			}

			cout << endl <<"Insert the money to reach: ";
			int limit = inputControl(1, 10000000);
			GOAL g;
			g.name = name;
			g.final = limit;
			goals.push_back(g);
			saveGoals();
			cout <<endl<< "Goal added succesfully";
			back();
			break;
		}
		case 5: {
			system("cls");
			cout << "----------------------" << endl;
			cout << " CONTRIBUTE TO A GOAL " << endl;
			cout << "----------------------" << endl << endl;
			if (goals.empty()) {
				cout << "Add a goal first";
				back();
				break;
			}
			cout << "What goal you want to contibute to?" << endl << endl;
			for (int i = 0;i < goals.size();i++) {
				cout << i + 1<<". " << goals[i].name << endl;
			}
			cout << "0. Exit" << endl;
			int g = inputControl(0, goals.size()) - 1;
			if (g == -1) {
				system("cls");
				break;
			}
			system("cls");
			cout << "----------------------" << endl;
			cout << " CONTRIBUTE TO A GOAL " << endl;
			cout << "----------------------" << endl << endl;
			cout << "Goal:        " << goals[g].final << "$" << endl;
			cout << "Accumulated: " << goals[g].accumulated<< "$" << endl << endl;
			cout << "How much you want to add?" << endl;
			int m = inputControl(1, 10000000);
			if (accounts.empty()) {
				cout << "Add an account first";
				back();
				break;
			}
			int p;
			while (true) {
				cout << "From which account you want to contribute?" << endl;
				for (int i = 0;i < accounts.size();i++) {
					cout << i + 1<<". " << accounts[i].name << endl;
				}
				p = inputControl(1, accounts.size()) - 1;
				if (accounts[p].money < m) {
					cout << "Not enough money in this account" << endl << endl;
					continue;
				}
				break;
			}
			TRANSACTION t;
			t.account = accounts[p].name;
			t.date = currentDay();
			t.amount = m;
			t.category = "";
			t.type = "transfer";
			t.toAccount = "Goal";
			tra.push_back(t);
			saveTransactions();
			goals[g].accumulated += m;
			accounts[p].money -= m;
			saveAccounts();
			if (goals[g].final <= goals[g].accumulated) {
				cout << endl << "YOU REACHED YOUR GOAL" << endl;
				goals.erase(goals.begin() + g);
				saveGoals();
				back();
				break;
			}
			else {
				cout << "Goal updated succesfully" << endl;
				saveGoals();
				back();
				break;
			}
			break;
		}
		}
	}
}

void debt() {
	while (true) {
		system("cls");
		cout << "---------------" << endl;
		cout << " DEBTS/CREDITS " << endl;
		cout << "---------------" << endl << endl;
		if (accounts.empty()) {
			cout << "Add an account first" << endl;
			back();
			return;
		}
		cout << "1. View debts/credits" << endl;
		cout << "2. Add debt/credit" << endl;
		cout << "3. Close debt/credit" << endl;
		cout << "4. Exit" << endl;
		int choice = inputControl(1, 4);
		if (choice == 4) {
			system("cls");
			return;
		}
		switch (choice) {
		case 1: {
			while (true) {
				system("cls");
				cout << "---------------" << endl;
				cout << " DEBTS/CREDITS " << endl;
				cout << "---------------" << endl << endl;
				cout << "1. Debts " << endl;
				cout << "2. Credits" << endl;
				cout << "3. Back" << endl;
				int p = inputControl(1, 3);
				if (p == 3) {
					system("cls");
					break;
				}
				switch (p) {
				case 1: {
					system("cls");
					cout << "-------------" << endl;
					cout << "    DEBTS    " << endl;
					cout << "-------------" << endl << endl;
					bool found = false;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "debt") {
							found = true;
							cout << debts[i].name << " to " << debts[i].person << " | " << debts[i].amount << "$" << endl;
						}
					}
					if (!found) {
						cout << "Add a debt first";
						back();
						continue;
					}
					back();
					break;
				}
				case 2: {
					system("cls");
					cout << "--------------" << endl;
					cout << "    CREDIT    " << endl;
					cout << "--------------" << endl << endl;
					bool found = false;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "credit") {
							found = true;
							cout << debts[i].name << "  " << debts[i].person << " to you " << " | " << debts[i].amount << "$" << endl;
						}
					}
					if (!found) {
						cout << "Add a credit first";
						back();
						continue;
					}
					back();
					break;
				}
				}
			}
			break;
		}
		case 2: {
			system("cls");
			cout << "------------------" << endl;
			cout << " ADD DEBTS/CREDIT " << endl;
			cout << "------------------" << endl << endl;
			cout << "1. Debt" << endl;
			cout << "2. Credit" << endl;
			cout << "3. Back" << endl;
			int p = inputControl(1, 3);
			if (p == 3) {
				system("cls");
				break;
			}
			switch (p) {
			case 1: {
				system("cls");
				cout << "--------------" << endl;
				cout << "   ADD DEBT   " << endl;
				cout << "--------------" << endl << endl;
				string name;
				while (true) {
					cout << "Insert the name of the debt" << endl;
					getline(cin, name);
					bool found = false;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "debt" && debts[i].name == name) {
							found = true;
							cout << "Name already in use" << endl;
							break;
						}
					}
					if (found) {
						continue;
					}
					break;
				}
				cout << "Who do you have to pay it to?" << endl;
				string pearson;
				getline(cin, pearson);
				cout << "How much do you have to pay?" << endl;
				int amount = inputControl(1, 10000000);
				DEBT d;
				d.name = name;
				d.person = pearson;
				d.amount = amount;
				d.type = "debt";
				debts.push_back(d);
				saveDebts();
				cout << "Debt added succesfully";
				back();
				break;
			}
			case 2 : {
				system("cls");
				cout << "--------------" << endl;
				cout << "  ADD CREDIT  " << endl;
				cout << "--------------" << endl << endl;
				string name;
				while (true) {
					cout << "Insert the name of the credit" << endl;
					getline(cin, name);
					bool found = false;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "credit" && debts[i].name == name) {
							found = true;
							cout << "Name already in use" << endl;
							break;
						}
					}
					if (found) {
						continue;
					}
					break;
				}
				string pearson;
				cout <<endl<< "Who needs to pay you?" << endl;
				getline(cin, pearson);
				cout << endl<<"How much do they have to pay you?" << endl;
				int amount = inputControl(1, 10000000);
				DEBT d;
				d.name = name;
				d.person = pearson;
				d.amount = amount;
				d.type = "credit";
				debts.push_back(d);
				saveDebts();
				cout << "credit added succesfully";
				back();
				break;
			}
			}
			break;
		}
		case 3: {
			while (true) {
				system("cls");
				cout << "-------------------" << endl;
				cout << " CLOSE DEBT/CREDIT " << endl;
				cout << "-------------------" << endl << endl;
				cout << "1. Debt" << endl;
				cout << "2. Credit" << endl;
				cout << "3. Back" << endl;
				int p = inputControl(1, 3);
				if (p == 3) {
					system("cls");
					break;
				}
				switch (p) {
				case 1: {
					system("cls");
					cout << "----------------" << endl;
					cout << "   CLOSE DEBT   " << endl;
					cout << "----------------" << endl << endl;
					bool found = false;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "debt") {
							found = true;
							break;
						}
					}
					if (!found) {
						cout << "Add a debt first";
						back();
						continue;
					}
					vector<DEBT> real;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "debt") {
							real.push_back(debts[i]);
						}
					}
					for (int i = 0;i < real.size();i++) {
						cout << i + 1 << ". " << real[i].name << endl;
					}
					cout << "0. Exit" << endl;
					int choice = inputControl(0, real.size()) - 1;
					if (choice == -1) {
						system("cls");
						break;
					}
					cout << endl <<"What account pays?" << endl;
					for (int i = 0; i < accounts.size();i++) {
						cout << i + 1 << ". " << accounts[i].name << endl;
					}
					int a = inputControl(1, accounts.size()) - 1;
					TRANSACTION t;
					t.account = accounts[a].name;
					t.amount = real[choice].amount;
					t.type = "transfer";
					t.toAccount = real[choice].name;
					t.date = currentDay();
					t.category = "";
					accounts[a].money -= real[choice].amount;
					for (int i = 0; i < debts.size(); i++) {
						if (debts[i].type == "debt" && debts[i].name == real[choice].name) {
							debts.erase(debts.begin() + i);
							break;
						}
					}
					tra.push_back(t);
					saveAccounts();
					saveTransactions();
					saveDebts();
					cout << endl << "Debit closed succesfully";
					back();
					break;
				}
				case 2: {
					system("cls");
					cout << "----------------" << endl;
					cout << "  CLOSE CREDIT  " << endl;
					cout << "----------------" << endl << endl;
					bool found = false;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "credit") {
							found = true;
							break;
						}
					}
					if (!found) {
						cout << "Add a credit first";
						back();
						continue;
					}
					vector<DEBT> real;
					for (int i = 0;i < debts.size();i++) {
						if (debts[i].type == "credit") {
							real.push_back(debts[i]);
						}
					}
					for (int i = 0;i < real.size();i++) {
						cout << i + 1 << ". " << real[i].name << endl;
					}
					cout << "0. Exit" << endl;
					int choice = inputControl(0, real.size()) - 1;
					if (choice == -1) {
						system("cls");
						break;
					}
					cout << endl << "What account get paid?" << endl;
					for (int i = 0; i < accounts.size();i++) {
						cout << i + 1 << ". " << accounts[i].name << endl;
					}
					int a = inputControl(1, accounts.size()) - 1;
					TRANSACTION t;
					t.account = accounts[a].name;
					t.amount = real[choice].amount;
					t.type = "income";
					t.toAccount = "";
					t.date = currentDay();
					t.category = "credit";
					accounts[a].money += real[choice].amount;
					for (int i = 0; i < debts.size(); i++) {
						if (debts[i].type == "credit" && debts[i].name == real[choice].name) {
							debts.erase(debts.begin() + i);
							break;
						}
					}
					tra.push_back(t);
					saveAccounts();
					saveTransactions();
					saveDebts();
					cout << endl << "Credit closed succesfully";
					back();
					break;
				}
				}
				break;
			}
			break;
		}
		}
	}
}

int main() {
	loadAccounts();
	loadTransactions();
	loadCategories();
	loadBudgets();
	loadGoals();
	loadDebts();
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
			history();
			break;
		}
		case 5: {
			stats();
			break;
		}
		case 6: {
			bag();
			break;
		}
		case 7: {
			debt();
			break;
		}
		case 8: {
			return 0;
		}
		}
	}
}
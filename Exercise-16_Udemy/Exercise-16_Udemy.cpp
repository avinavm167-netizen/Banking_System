#include<iostream>
#include<fstream>
#include<map>
using namespace std;
class Account {
private:
	string firstName, lastName;
	double balance;
	static int NextaccNo;
	int accNo;
public:
	Account() {
		firstName = "";
		lastName = "";
		balance = 0.0;
		accNo = 0;
	}
	Account(string fn, string ln, double b) {
		firstName = fn;
		lastName = ln;
		balance = b;
		accNo = NextaccNo;
		NextaccNo++;
	}
	string getfirstName() { return firstName; }
	string getlastName() { return lastName; }
	double getbalance() { return balance; }
	int getaccNo() { return accNo; }
	void Deposit(double amt) { balance += amt; }
	void Withdraw(double amt) { balance -= amt; }
	friend ofstream& operator <<(ofstream& ofs, Account& a);
	friend ifstream& operator >>(ifstream& ifs, Account& a);
	friend ostream& operator <<(ostream& os, Account& a);
};
int Account::NextaccNo = 1;
ofstream& operator <<(ofstream& ofs, Account& a) {
	ofs << a.firstName << " ";
	ofs << a.lastName << endl;
	ofs << a.balance << endl;
	ofs << a.accNo << endl;
	return ofs;
}
ifstream& operator >>(ifstream& ifs, Account& a) {
	ifs >> a.firstName;
	ifs >> a.lastName;
	ifs >> a.balance;
	ifs >> a.accNo;
	return ifs;
}
ostream& operator <<(ostream& os, Account& a) {
	os << "First Name:" << a.getfirstName() << endl;
	os << "Last Name:" << a.getlastName() << endl;
	os << "Balance:" << a.getbalance() << endl;
	os << "Account Number:" << a.getaccNo() << endl;
	return os;
}
class Bank {
private:
	map<long, Account>accounts;
public:
	Bank() {
		Account acc;
		ifstream infile;
		infile.open("Bank.txt");
		if (!infile) {
			cout<<"File not present"<<endl;
		}
		while (infile >> acc) {
			accounts.insert(pair<long, Account>(acc.getaccNo(), acc));

		}
		infile.close();
	}
	Account OpenAccount(string fn, string ln, double b) {
		ofstream outfile;
		Account newAccount(fn, ln, b);
		accounts.insert(pair<long, Account>(newAccount.getaccNo(), newAccount));
		outfile.open("Bank.txt", ios::trunc);
		map<long, Account>::iterator itr;
		for (itr = accounts.begin();itr != accounts.end();itr++) {
			outfile << itr->second;
		}
		outfile.close();
		return newAccount;
	}
	Account Enquiry(int an) {
		map<long, Account>::iterator itr;
		itr = accounts.find(an);
		return itr->second;
	}
	Account Deposit(int an, double amt) {
		map<long, Account>::iterator itr;
		itr = accounts.find(an);
		itr->second.Deposit(amt);
		return itr->second;
	}
	Account Withdraw(int an, double amt) {
		map<long, Account>::iterator itr;
		itr = accounts.find(an);
		itr->second.Withdraw(amt);
		return itr->second;
	}
	void closeAccount(int an) {
		map<long, Account>::iterator itr;
		itr = accounts.find(an);
		cout << "Account has been DELETED permanently";
		accounts.erase(an);
	}
	void ShowAllAccounts() {
		map<long, Account>::iterator itr;
		for (itr = accounts.begin();itr != accounts.end();itr++) {
			cout << itr->first << endl << itr->second;
		}
	}
	~Bank() {
		ofstream outfile;
		outfile.open("Bank.txt", ios::trunc);
		map<long, Account>::iterator itr;
		for (itr = accounts.begin();itr != accounts.end(); itr++) {
			outfile << itr->second;
		}
		outfile.close();
	}

};
//Open an Account-> First Name,Last Name,Balance
//Balance Enquiry
//Deposit
//Withdrawl
//Close an Account
//Show all Accounts
//Quit
int main() {
	Bank ba;
	Account acc;
	string fn, ln;
	double b, amt;
	int choice =0;
	int an;
	cout << "**************** BANKING SYSTEM ****************" << endl;
	do {
		cout << "CHOOSE 1 -> To Open an Account" << endl;
		cout << "CHOOSE 2 -> Enquiry about your current Balance" << endl;
		cout << "CHOOSE 3 -> To Deposit money into your account" << endl;
		cout << "CHOOSE 4 -> To Withdraw money from your account" << endl;
		cout << "CHOOSE 5 -> To close your account" << endl;
		cout << "CHOOSE 6 -> To show all the accounts" << endl;
		cout << "CHOOSE 7 -> To exit" << endl;

		cout << "Enter your choice:";
		cin >> choice;

		switch (choice) {
		case 1:
			cout << "Enter your First Name:";
			cin >> fn;
			cout << "Enter your Last Name:";
			cin >> ln;
			cout << "Enter initial Balance:";
			cin >> b;
			acc = ba.OpenAccount(fn, ln, b);
			cout << "Account has been Created" << endl;
			cout << acc;
			break;
		case 2:
			cout << "Enter your Account Number:";
			cin >> an;
			acc=ba.Enquiry(an);
			cout << acc;
			break;
		case 3:
			cout << "Enter your Account Number:";
			cin >> an;
			cout << "Enter the ammount to deposit:";
			cin >> amt;
			acc = ba.Deposit(an, amt);
			break;
		case 4:
			cout << "Enter your Account Number:";
			cin >> an;
			cout << "Enter the amount to withdraw:";
			cin >> amt;
			acc = ba.Withdraw(an, amt);
			break;
		case 5:
			cout << "Enter your account number";
			cin >> an;
			ba.closeAccount(an);
			cout << "Your account has been closed";
			break;
		case 6:
			ba.ShowAllAccounts();
			break;
		case 7:
			cout << "Thanks for visiting";
			break;
		}
	} while (choice != 7);
	return 0;
}
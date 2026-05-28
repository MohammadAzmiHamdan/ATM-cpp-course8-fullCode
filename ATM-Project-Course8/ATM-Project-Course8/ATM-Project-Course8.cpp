#include <iostream>
#include<string >
#include<vector>
#include<iomanip>
#include<fstream>

using namespace std;

void ShowATMMainMenue();
void Login();
void GoBackToMainMenu();
void  PerformQuickWithdraw(int Amount);


struct stClient {

	string AccountNumber = "";
	string PinCode = "";
	string ClientName = "";
	string Phone = "";
	double Balance = 0;
	bool MarkForDelete = false;
};
enum enATMMainMenuOptions {
	eQuickWithdraw = 1, eNormalWithdraw = 2,
	eDeposit = 3, eBalance = 4, eLogout = 5

};
enum enQuickWithdrawOptions {
	eTwenty = 1, eFifty = 2, eOneHundred = 3,
	eTwoHundreds = 4, eFourHundreds = 5,
	eSixHunderds = 6, eEightHundreds = 7,
	eOneThousand = 8, eExit = 9

};
stClient CurrentClient;
const string ClientsFileName = "Clients.txt";



vector<string> SplitString(string S1, string Delim = "#//#") {
	string Word;
	size_t Pos;
	vector<string>vDataString;
	while ((Pos = S1.find(Delim)) != string::npos) {
		Word = S1.substr(0, Pos);
		if (Word != "") {
			vDataString.push_back(Word);
		}

		S1.erase(0, Pos + Delim.length());

	}
	if (S1 != "") {
		vDataString.push_back(S1);
	}
	return vDataString;


}
stClient ConvertFromLineToRecord(const string& DataLine) {
	stClient Client;
	vector<string> DataSplited = SplitString(DataLine, "#//#");
	if (DataSplited.size() == 5) {
		Client.AccountNumber = DataSplited[0];
		Client.PinCode = DataSplited[1];
		Client.ClientName = DataSplited[2];
		Client.Phone = DataSplited[3];
		Client.Balance = stod(DataSplited[4]);

	}return Client;

}
string ConvertFromClientRecordToLine(const stClient& Client, string  Delim = "#//#") {
	string Line = Client.AccountNumber + Delim;
	Line += Client.PinCode + Delim;
	Line += Client.ClientName + Delim;
	Line += Client.Phone + Delim;
	Line += std::to_string(Client.Balance) + Delim;
	return Line;
}
vector <stClient> LoadClientsDataFromFile(const string& ClientsFileName) {
	fstream MyFile;
	MyFile.open(ClientsFileName, ios::in);
	vector<stClient> vClients;
	if (MyFile.is_open()) {
		string DataLine;

		stClient Client;
		while (getline(MyFile, DataLine))
		{
			Client = ConvertFromLineToRecord(DataLine);
			if (Client.AccountNumber != "")
				vClients.push_back(Client);

		}
		MyFile.close();
	}

	return vClients;

}
void SaveClientsDataToFile(const string& ClientsFileName,  vector<stClient>& vClients) {

	fstream MyFile;
	MyFile.open(ClientsFileName, ios::out);

	if (MyFile.is_open()) {
		string DataLine;
		for (const stClient& C : vClients) {
			if (C.MarkForDelete == false) {
				DataLine = ConvertFromClientRecordToLine(C);
				MyFile << DataLine << endl;
			}

		}

		MyFile.close();
	}
	else {

		cout << "\aFile ( " << ClientsFileName << " ) Can Not Open !";
	}

}

bool IsDivisibleByFive(int num) {
	return num % 5 == 0;
}


bool DepositBalanceToClient(  double Amount, vector<stClient> vClients) {
	char Answer = 'n';
	cout << "Are you sure you want perform this transaction? y/n? ";
	cin >> Answer;
	if (tolower(Answer) == 'y') {
		for (stClient& C : vClients) {
			if (C.AccountNumber == CurrentClient.AccountNumber && C.PinCode == CurrentClient.PinCode)
			{
				CurrentClient.Balance += Amount;
				C.Balance += Amount;
				SaveClientsDataToFile(ClientsFileName, vClients);
				cout << "\nDone Successfully. New Balance is: " << CurrentClient.Balance << endl;
				return true;


			}
		}
		
		
		
	}
	return false;

}
void ShowDepositScreen() {
	system("cls");
	cout << "\n==================================\n";
	cout << "\n         Deposit Screen.\n";
	cout << "\n==================================\n";
	const vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	double Amount = 0;
	do {

		cout << "Please enter an positive amount?";
		cin >> Amount;

	} while (Amount < 0);


	DepositBalanceToClient(Amount, vClients);



}


void ShowCheckBalanceScreen() {
	system("cls");
	cout << "\n==================================\n";
	cout << "\n       Check Balance Screen.\n";
	cout << "\n==================================\n";
	cout << "\nYour Balance is " << CurrentClient.Balance << endl;
	GoBackToMainMenu();

}



void ShowNormalWithdrawScreen() {
	system("cls");
	cout << "\n==================================\n";
	cout << "\n      Normal Withdraw.\n";
	cout << "\n==================================\n";
	const vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	double Amount = 0;
	do {

		cout << "Please enter an amount multiple of 5's ?";
		cin >> Amount;

	} while (!IsDivisibleByFive(Amount));

	while (Amount > CurrentClient.Balance) {

		cout << "\nThe Amount Exceeds your balance, make another choice. ";
		cout << "\nPlease enter another amount? ";
		cin >> Amount;

	}
	DepositBalanceToClient( Amount * -1, vClients);


}


void PerformQuickWithdrawMenueOptions(enQuickWithdrawOptions QuickWithDrawMenuOption) {
	switch (QuickWithDrawMenuOption) {
	case enQuickWithdrawOptions::eTwenty:

		PerformQuickWithdraw(20);

		break;
	case enQuickWithdrawOptions::eFifty:

		PerformQuickWithdraw(50);


		break;
	case enQuickWithdrawOptions::eOneHundred:

		PerformQuickWithdraw(100);

		break;
	case enQuickWithdrawOptions::eTwoHundreds:
		PerformQuickWithdraw(200);
		break;
	case enQuickWithdrawOptions::eFourHundreds:
		PerformQuickWithdraw(400);
		break;
	case enQuickWithdrawOptions::eSixHunderds:
		PerformQuickWithdraw(600);
		break;
	case enQuickWithdrawOptions::eEightHundreds:
		PerformQuickWithdraw(800);
		break;
	case enQuickWithdrawOptions::eOneThousand:
		PerformQuickWithdraw(1000);
		break;
	case enQuickWithdrawOptions::eExit:
		ShowATMMainMenue();
		break;
	}
}
short ReadQuickWithdrawOptions() {
	short Choice = 0;
	while (Choice <= 0 || Choice > 9) {
		cout << "\nChoose what do you want to do? [1 to 9]? ";
		cin >> Choice;
	}
	return Choice;

}
void ShowQuickWithdrawScreen() {

	system("cls");
	cout << "\n==================================\n";
	cout << "\n      Quick Withdraw.\n";
	cout << "\n==================================\n";
	cout << "\n       [1]20            [2]50   \n";
	cout << "\n       [3]100           [4]200   \n";
	cout << "\n       [5]400           [6]600   \n";
	cout << "\n       [7]800           [8]1000   \n";
	cout << "\n       [9] Logout.\n";
	cout << "\n================================\n";
	cout << "Your Balance is  " << CurrentClient.Balance << endl;
	PerformQuickWithdrawMenueOptions(enQuickWithdrawOptions(ReadQuickWithdrawOptions()));


}

void PerformATMMainMenuOptions(enATMMainMenuOptions ATMMainMenuOption) {
	switch (ATMMainMenuOption) {
	case enATMMainMenuOptions::eQuickWithdraw:

		system("cls");
		ShowQuickWithdrawScreen();
		GoBackToMainMenu();
		break;
	case enATMMainMenuOptions::eNormalWithdraw:
		system("cls");
		ShowNormalWithdrawScreen();
		GoBackToMainMenu();
		break;
	case enATMMainMenuOptions::eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToMainMenu();
		break;
	case enATMMainMenuOptions::eBalance:
		system("cls");
		ShowCheckBalanceScreen();
		GoBackToMainMenu();
		break;
	case enATMMainMenuOptions::eLogout:
		system("cls");
		Login();
		break;
	}
}
short ReadATMMainMenuOptions() {
	short Choice = 0;
	while (Choice <= 0 || Choice > 5) {
		cout << "Choose what do you want to do? [1 to 5]? ";
		cin >> Choice;
	}
	return Choice;

}
void ShowATMMainMenue() {

	system("cls");
	cout << "\n==================================\n";
	cout << "\n      ATM Main Menue Screen.\n";
	cout << "\n==================================\n";
	cout << "\n      [1] Quick Withdraw.\n";
	cout << "\n      [2] Normal Withdraw.\n";
	cout << "\n      [3] Deposit.\n";
	cout << "\n      [4] Check Balance .\n";
	cout << "\n      [5] Logout.\n";
	cout << "\n================================\n";
	PerformATMMainMenuOptions(enATMMainMenuOptions(ReadATMMainMenuOptions()));


}
void GoBackToMainMenu() {
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowATMMainMenue();
} 
void PerformQuickWithdraw(int Amount) {
	const vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	while (Amount > CurrentClient.Balance) {

		cout << "\nThe Amount Exceeds your balance, make another choice. ";
		PerformQuickWithdrawMenueOptions(enQuickWithdrawOptions(ReadQuickWithdrawOptions()));

	}
	DepositBalanceToClient(Amount * -1, vClients);


}

bool FindClientByAccountNumberAndPinCode(const string& AccountNumber,const string&PinCode,stClient& Client)
{

	const vector<stClient> vClient = LoadClientsDataFromFile(ClientsFileName);
	for (const stClient& C : vClient) {
		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode) {
			Client=C;
			return true;
		}
	}
	return false;
}
bool LoadClientInfo(const string& AccountNumber, const string& PinCode) {

	return FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, CurrentClient);

}
void Login() {

	bool LoginFaild = false;
	string AccountNumber, PinCode;

	do {
		system("cls");
		cout << "\n---------------------------------\n";
		cout << "\tLogin Screen";
		cout << "\n---------------------------------\n";

		if (LoginFaild) {
			cout << "\n\aInvlaid AccountNumber/PinCode!\n\n";
		}

		cout << "Please enter AccountNumber ?\n";
		getline(cin >> ws, AccountNumber);
		cout << "Please enter User PinCode?\n";
		getline(cin >> ws, PinCode);


		LoginFaild = !LoadClientInfo(AccountNumber, PinCode);
	} while (LoginFaild);

	ShowATMMainMenue();

}

int main() {

	Login();
	system("pause>0");
	return 0;

}
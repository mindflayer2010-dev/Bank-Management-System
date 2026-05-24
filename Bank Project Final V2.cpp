#include<iostream>
#include<string>
#include<iomanip>
#include<fstream>
#include<vector>
#include<limits>
using namespace std;
const string Clientsfilename = "CLIENTSFinal.txt";

void ShowMainMenue();
void ShowTransactionsMenue();

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phonenumber;
	double Balance;
	bool MarkforDelete = false;
};

vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord;
	while ((pos = S1.find(Delim)) != string::npos)
	{
		sWord = S1.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}

sClient ConvertLineToRecord(string Line, string Separator = "#//#")
{
	sClient Client;
	vector < string> vClientData;
	vClientData = SplitString(Line, Separator);

	if (vClientData.size() >= 5)
	{
		Client.AccountNumber = vClientData[0];
		Client.PinCode = vClientData[1];
		Client.Name = vClientData[2];
		Client.Phonenumber = vClientData[3];
		Client.Balance = stod(vClientData[4]);
	}

	return Client;
}

string ConvertRecordtoLine(sClient Client, string Separator = "#//#")
{
	string stClientData = "";

	stClientData += Client.AccountNumber + Separator;
	stClientData += Client.PinCode + Separator;
	stClientData += Client.Name + Separator;
	stClientData += Client.Phonenumber + Separator;
	stClientData += to_string(Client.Balance);

	return stClientData;
}

bool ClientExistsByAccountNumber(string Accountnumber, string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in); // open file to read
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			if (Line == "") continue;
			Client = ConvertLineToRecord(Line);
			if (Client.AccountNumber == Accountnumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

sClient ReadNewClient()
{
	sClient Client;
	cout << "Enter Account number? ";
	getline(cin >> ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber, Clientsfilename))
	{
		cout << "\nClient With [" << Client.AccountNumber <<
			"] Already Exists, Enter Another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Enter The Pin Code? ";
	getline(cin, Client.PinCode);

	cout << "Enter The Client Name? ";
	getline(cin, Client.Name);

	cout << "Enter The Client phone Number? ";
	getline(cin, Client.Phonenumber);

	cout << "Enter The Client Balance? ";
	while (!(cin >> Client.Balance))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid Number! Please enter a valid decimal number: ";
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	return Client;
}

vector <sClient> LoadClientsDataFromFile(string FileName)
{
	vector<sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in); // open file to read

	if (MyFile.is_open())
	{
		string Line;
		sClient Client;

		while (getline(MyFile, Line))
		{
			if (Line == "") continue;
			Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

void PrintClientRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phonenumber;
	cout << "| " << setw(12) << left << fixed << setprecision(2) << Client.Balance;
}


void PrintClientRecordBalanceLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << fixed << setprecision(2) << Client.Balance;
}


void ShowAllClientsScreen()
{
	vector <sClient> vClients =
		LoadClientsDataFromFile(Clientsfilename);

	cout << "\n\t\t\t\t\tClients List (" << vClients.size() <<
		")Clients.";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	if (vClients.size() == 0)
	{
		cout << "\t\t\t\tNo Clients Available in the System!";
	}
	else
	{
		for (sClient Client : vClients)
		{
			PrintClientRecordLine(Client);
			cout << endl;
		}

	}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}


void ShowTotalbalance()
{
	vector<sClient> vClients =
		LoadClientsDataFromFile(Clientsfilename);
	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ")Client(s).";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	double TotalBalances = 0;

	if (vClients.size() == 0)
	{
		cout << "\t\t\t\tNo Clients Available In The System!";
	}
	else
	{
		for (sClient Client : vClients)
		{
			PrintClientRecordBalanceLine(Client);
			TotalBalances += Client.Balance;

			cout << endl;
		}
	}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "\t\t\t\t\t Total Balances = " << fixed << setprecision(2) << TotalBalances;
}


void PrintClientCard(sClient Client)
{
	cout << "\nthe Following Are Client Details:\n";
	cout << "-----------------------------------";
	cout << "\nAccount number: " << Client.AccountNumber;
	cout << "\nPin Code: " << Client.PinCode;
	cout << "\nClient Name: " << Client.Name;
	cout << "\nClient Phone: " << Client.Phonenumber;
	cout << "\nClient Balance: " << fixed << setprecision(2) << Client.Balance;
	cout << "\n-----------------------------------\n";
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

sClient ChangeClientRecord(string Accountnumber)
{
	sClient Client;

	Client.AccountNumber = Accountnumber;

	cout << "\n\nEnter the Pin Code? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone Number? ";
	getline(cin, Client.Phonenumber);

	cout << "Enter Balance? ";
	while (!(cin >> Client.Balance))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid Number! Please enter a valid decimal number: ";
	}
	return Client;
}

bool MarkClientForDelete(string Accountnumber, vector <sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == Accountnumber)
		{
			C.MarkforDelete = true;
			return true;
		}
	}
	return false;
}

vector <sClient> SaveClientsDataToFile(string FileName, vector <sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out); // open file to overwrite

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkforDelete == false)
			{
				DataLine = ConvertRecordtoLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app); // open file to append

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(Clientsfilename, ConvertRecordtoLine(Client));
}

void AddNewClients()
{
	char AddMore = 'Y';
	do
	{
		system("cls");
		cout << "Adding new Client:\n\n";
		AddNewClient();
		cout << "\nClient Added Successfully, Do you want to add more clients? Y/N? ";
		cin >> AddMore;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	} while (toupper(AddMore) == 'Y');
}

bool DeleteClientByAccountNumber(string Accountnumber,
	vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(Accountnumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want to delete this client? Y/N? ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			MarkClientForDelete(Accountnumber, vClients);
			SaveClientsDataToFile(Clientsfilename, vClients);
			vClients = LoadClientsDataFromFile(Clientsfilename);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number [" <<
			Accountnumber << "] Not Found.";
		return false;
	}
	return false;
}

bool UpdateClientByAccountNumber(string Accountnumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(Accountnumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want to update this client? Y/N? ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == Accountnumber)
				{
					C = ChangeClientRecord(Accountnumber);
					break;
				}
			}
			SaveClientsDataToFile(Clientsfilename, vClients);

			cout << "\n\nClient Updated Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\n\nClient With Account Number [" << Accountnumber << "] Not Found.";
		return false;
	}
	return false;
}

bool DepositBalanceToClientByAccount(string AccountNumber, double Amount, vector<sClient>& vClients)
{
	char Answer = 'n';
	cout << "\n\nAre You Sure you Want To Preform This Transaction? Y/N ? ";
	cin >> Answer;
	if (Answer == 'Y' || Answer == 'y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.Balance += Amount;
				SaveClientsDataToFile(Clientsfilename, vClients);
				cout << "\n\nDone Successfully. New Balance Is: " << fixed << setprecision(2) << C.Balance;
				return true;
			}
		}
		return false;
	}
	return false;
}

string ReadClientAccountNumber()
{
	string Accountnumber = "";
	cout << "Enter Client Account Number? ";
	cin >> Accountnumber;
	return Accountnumber;
}

void ShowDeleteClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient> vClients
		= LoadClientsDataFromFile(Clientsfilename);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdatedClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient> vClients
		= LoadClientsDataFromFile(Clientsfilename);
	string Accountnumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(Accountnumber, vClients);
}

void ShowAddNewClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Client Screen";
	cout << "\n-----------------------------------\n";
	AddNewClients();
}

void ShowFindClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients
		= LoadClientsDataFromFile(Clientsfilename);
	sClient Client;
	string Accountnumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(Accountnumber, vClients, Client))
		PrintClientCard(Client);
	else
		cout << "\nClient with Account Number [" <<
		Accountnumber << "] Not Found.";
}

void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tEnd Screen :-)";
	cout << "\n-----------------------------------\n";
}

void ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";

	sClient Client;
	vector<sClient> vClients =
		LoadClientsDataFromFile(Clientsfilename);
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient With [" << AccountNumber << "] Dose Not Exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}
	PrintClientCard(Client);
	double Amount = 0;
	cout << "\nPlease Enter Deposit Amount? ";

	while (!(cin >> Amount))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid Amount! Please enter a valid deposit amount: ";
	}

	DepositBalanceToClientByAccount(AccountNumber, Amount, vClients);
}

void ShowWithDrawScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tWithdraw Screen";
	cout << "\n-----------------------------------\n";

	sClient Client;

	vector<sClient> vClients =
		LoadClientsDataFromFile(Clientsfilename);
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient With [" << AccountNumber << "] Does Not Exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}
	PrintClientCard(Client);
	double Amount = 0;
	cout << "\nPlease Enter Withdraw Amount? ";

	while (!(cin >> Amount))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid Amount! Please enter a valid withdraw amount: ";
	}

	while (Amount > Client.Balance)
	{
		cout << "\nAmount Exceeds The Balance, You Can Withdraw Up To : " << fixed << setprecision(2) << Client.Balance << endl;
		cout << "Please Enter Another Amount? ";

		while (!(cin >> Amount))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid Amount! Enter a valid number: ";
		}
	}
	DepositBalanceToClientByAccount(AccountNumber, Amount * -1, vClients);
}

void ShowTotalBalancesScreen()
{
	ShowTotalbalance();
}

// Transfer Screen function
void ShowTransferScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tTransfer Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient> vClients = LoadClientsDataFromFile(Clientsfilename);
	sClient SourceClient, DestinationClient;

	cout << "\nPlease enter Account Number to Transfer From: ";
	string SourceAccountNumber = ReadClientAccountNumber();
	while (!FindClientByAccountNumber(SourceAccountNumber, vClients, SourceClient))
	{
		cout << "\nClient With [" << SourceAccountNumber << "] Does Not Exist.\n";
		SourceAccountNumber = ReadClientAccountNumber();
	}
	PrintClientCard(SourceClient);

	cout << "\nPlease enter Account Number to Transfer To: ";
	string DestinationAccountNumber = ReadClientAccountNumber();
	while (!FindClientByAccountNumber(DestinationAccountNumber, vClients, DestinationClient) || DestinationAccountNumber == SourceAccountNumber)
	{
		if (DestinationAccountNumber == SourceAccountNumber)
			cout << "\nCannot transfer to the same account!\n";
		else
			cout << "\nClient With [" << DestinationAccountNumber << "] Does Not Exist.\n";
		DestinationAccountNumber = ReadClientAccountNumber();
	}
	PrintClientCard(DestinationClient);

	double Amount = 0;
	cout << "\nPlease Enter Transfer Amount? ";
	while (!(cin >> Amount) || Amount <= 0)
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid Amount! Enter a positive number: ";
	}

	while (Amount > SourceClient.Balance)
	{
		cout << "\nAmount Exceeds Available Balance (" << SourceClient.Balance << ")!\n";
		cout << "Please Enter Another Amount? ";
		while (!(cin >> Amount) || Amount <= 0)
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid Amount! Enter a valid number: ";
		}
	}

	char Answer = 'n';
	cout << "\nAre you sure you want to perform this transfer? Y/N? ";
	cin >> Answer;
	if (tolower(Answer) == 'y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == SourceAccountNumber)
				C.Balance -= Amount;
			if (C.AccountNumber == DestinationAccountNumber)
				C.Balance += Amount;
		}
		SaveClientsDataToFile(Clientsfilename, vClients);
		cout << "\nTransfer Executed Successfully!\n";
	}
}

enum enTransactionMenuOptions
{
	eDeposit = 1, eWithdraw = 2,
	eShowTotalBalances = 3, eTransfer = 4, eShowMainMenu = 5 // ADJUSTED: Added eTransfer
};

enum enMainMenuOptions
{
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eShowTransactionsMenu = 6,
	eExit = 7
};

void GoBackToMainMenu()
{
	cout << "\nPress Any key to go back to Main Menu... ";
	system("pause>0");
	ShowMainMenue();
}

void GoBackToTransactionsMenu()
{
	cout << "\n\nPress Any Key To Go Back To Transactions Menu...";
	system("pause>0");
	ShowTransactionsMenue();
}

short ReadTransactionsMenueOption()
{
	short Choice = 0;
	while (!(cin >> Choice) || Choice < 1 || Choice > 5) // ADJUSTED: 1 to 5 range validation
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Choose What You Want To Do ? [1 to 5]? ";
	}
	return Choice;
}

short ReadMainMenueOption()
{
	short Choice = 0;
	while (!(cin >> Choice) || Choice < 1 || Choice > 7)
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Choose what do you want to do? [1 to 7]? ";
	}
	return Choice;
}

void PerformTransactionsMenuOption(enTransactionMenuOptions
	TransactionMenuOption)
{
	switch (TransactionMenuOption)
	{
	case eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionsMenu();
		break;
	case eWithdraw:
		system("cls");
		ShowWithDrawScreen();
		GoBackToTransactionsMenu();
		break;
	case eShowTotalBalances:
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransactionsMenu();
		break;
	case eTransfer: // NEW HANDLER: Routes menu choice to transfer screen
		system("cls");
		ShowTransferScreen();
		GoBackToTransactionsMenu();
		break;
	case eShowMainMenu:
		ShowMainMenue();

	}
}

void ShowTransactionsMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tTransactions Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Transfer.\n";       // NEW MENU OPTION
	cout << "\t[5] Main Menue.\n";     // ADJUSTED POSITION
	cout << "===========================================\n";
	PerformTransactionsMenuOption((enTransactionMenuOptions)ReadTransactionsMenueOption());

}

void PerformMainMenuOption(enMainMenuOptions mainMenuOption)
{
	switch (mainMenuOption)
	{
	case eListClients:
		system("cls");
		ShowAllClientsScreen();
		GoBackToMainMenu();
		break;
	case eAddNewClient:
		system("cls");
		ShowAddNewClientScreen();
		GoBackToMainMenu();
		break;
	case eDeleteClient:
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenu();
		break;
	case eUpdateClient:
		system("cls");
		ShowUpdatedClientScreen();
		GoBackToMainMenu();
		break;
	case eFindClient:
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenu();
		break;
	case eShowTransactionsMenu:
		system("cls");
		ShowTransactionsMenue();
		break;
	case eExit:
		system("cls");
		ShowEndScreen();
		break;
	}
}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Exit.\n";
	cout << "===========================================\n";
	PerformMainMenuOption((enMainMenuOptions)ReadMainMenueOption());
}

int main()
{
	ShowMainMenue();
	system("pause>0");
	return 0;
}
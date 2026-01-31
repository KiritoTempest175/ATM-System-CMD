#include <iostream>
#include <conio.h>
#include <fstream>
#include <iomanip>

using namespace std;

string user, pass;
double balance = 0, cash;
int note500 = 0, note1000 = 0, note5000 = 0;

void options();

void user1()
{
    ifstream username("user.txt");

    if(username.is_open())
	{
        username>>user>>pass;
        username.close();

        cout<<"\nWelcome back: "<<user<<"!"<<endl;
    }
	else
	{
        ofstream newuser("user.txt");

        cout<<"\nYou are a new user. Please enter your username and password."<< endl;
        cout<<"Username: ";
		cin>>user;
        cout<<"Password: "; 
		cin>>pass;

        if (newuser.is_open())
		{
            newuser<<user<<" "<<pass;
            newuser.close();
            cout<<"Your credentials have been saved."<<endl;
        } 
		else 
		{
            cout<<"Error: Unable to open the file to save credentials."<<endl;
        }
    }
}

void load_balance()
{
    ifstream infile("account.txt");
    if(infile.is_open())
	{
        infile>>balance;
        infile.close();
    }
	else
	{
        balance= 1000000;
    }
}

void save_balance()
{
    ofstream outfile("account.txt");
    if(outfile.is_open())
	{
        outfile<<balance;
        outfile.close();
    }
	else
	{
        cout<<"\nError saving balance to file.";
    }
}

void start_screen()
{
	system("cls");
	cout<<"================================================================="<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                    AUTOMATED TELLER MACHINE                   |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                NATIONAL UNIVERSITY OF TECHNOLOGY              |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"================================================================="<<endl;
	getch();
}

void registration_no()
{
	system("cls");
	cout<<"================================================================="<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                    Name: Muhammad Mobeen                      |"<<endl;
	cout<<"|         Registration No: F24607066                            |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                    Name: Muhammad Huzaifa Zaman               |"<<endl;
	cout<<"|         Registration No: F24607096                            |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                    Name: Sohaib Shahid                        |"<<endl;
	cout<<"|         Registration No: F24607099                            |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                    Name: Mohammad Ali Shah                    |"<<endl;
	cout<<"|         Registration No: F24607060                            |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|                    Name: Muhammad Usman                       |"<<endl;
	cout<<"|         Registration No: F24607094                            |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"================================================================="<<endl;
	getch();
}

void logTransaction(double withdrawalAmount, int note5000, int note1000, int note500)
{
    cout<<"\n--- Transaction Log ---\n";
    cout<<"Withdrawal Amount: Rs. "<<withdrawalAmount<<"\n";
    cout<<"5000 Notes: "<<note5000<<"\n";
    cout<<"1000 Notes: "<< note1000<<"\n";
    cout<<"500 Notes: "<<note500<<"\n";
    cout<<"Remaining Balance: Rs. "<<fixed<<setprecision(2)<<balance<<"\n";
    cout<<"------------------------\n";
}

void receipt()
{
	cout<<"\nDo you want a receipt? (y/n): ";
    char receiptChoice= getch();
    if(receiptChoice == 'y' || receiptChoice == 'Y')
	{
        cout<<"\n--- ATM RECEIPT ---\n";
        cout<<"Amount withdrawn: Rs. " << (note5000 * 5000 + note1000 * 1000 + note500 * 500) << "\n";
        cout<<"5000 Notes: " << note5000 << "\n";
        cout<<"1000 Notes: " << note1000 << "\n";
        cout<<"500 Notes: " << note500 << "\n";
        cout<<"Remaining Balance: Rs. " << fixed << setprecision(2) << balance << "\n";
        cout<<"Thank you for using the ATM!\n";
    	cout<<"Date: "<<__DATE__<<endl<<"Time: "<<__TIME__<<endl;
    }
    getch();
}

void save_receipt()
{
	ofstream savefile("receipt.txt");
	if(savefile.is_open())
	{
		savefile<<"\n--- Transection History ---\n";
    	savefile<<"Amount withdrawn: Rs. " << (note5000 * 5000 + note1000 * 1000 + note500 * 500) << "\n";
    	savefile<<"5000 Notes: " << note5000 << "\n";
    	savefile<<"1000 Notes: " << note1000 << "\n";
    	savefile<<"500 Notes: " << note500 << "\n";
    	savefile<<"Remaining Balance: Rs. " << fixed << setprecision(2) << balance << "\n";
    	savefile<<"Date: "<<__DATE__<<endl<<"Time: "<<__TIME__<<endl;
		savefile.close();
	}
}

void withdrawCash()
{
	
    double withdrawalAmount;
	int noteChoice;

    cout<<"\nEnter the withdrawal amount: Rs. ";
    cin>>withdrawalAmount;

    if(withdrawalAmount <= balance)
	{
        cout<<"\nPlease choose the type of notes you want to withdraw:\n";
        cout<<"1. 5000 Notes\n";
        cout<<"2. 1000 Notes\n";
        cout<<"3. 500 Notes\n";
        cout<<"Enter your choice: ";
        cin>>noteChoice;

    switch(noteChoice)
	{
        case 1:
            note5000= withdrawalAmount / 5000;
            withdrawalAmount -= note5000 * 5000;
            break;
        case 2:
            note1000= withdrawalAmount / 1000;
            withdrawalAmount -= note1000 * 1000;
            break;
        case 3:
            note500= withdrawalAmount / 500;
            withdrawalAmount -= note500 * 500;
            break;
        default:
            cout<<"\a";
            return;
}

    if (withdrawalAmount > 0)
	{
        cout<<"Sorry, the amount cannot be withdrawn with the available denominations.\n";
        getch();
    }
	else
	{
        balance -= (note5000 * 5000 + note1000 * 1000 + note500 * 500);
        cout<< "\nWithdrawal successful!\n";
        cout<< "5000 Notes: " << note5000 << "\n";
        cout<< "1000 Notes: " << note1000 << "\n";
        cout<< "500 Notes: " << note500 << "\n";
        logTransaction((note5000 * 5000 + note1000 * 1000 + note500 * 500), note5000, note1000, note500);
		receipt();
		save_balance();
		save_receipt();
    }
    }
    else
    {
        cout<<"Error: Insufficient balance.\n";
        getch();
    }
}

void showMenu()
{
	system("cls");
    int choice;
    do
	{
		system("cls");
        cout<<"\nATM Menu:\n";
        cout<<"1. Withdraw Cash\n";
        cout<<"2. Exit\n";
		cout<<"\nPlease choose the following options: ";
        choice=getch(); 

    switch(choice)
	{
        case '1':
            withdrawCash();
            break;
        case '2':
        	options();
            break;
        default:
            cout << "\a";
    }
    }
	while(choice != '2');
	getch();
}
void deposit_receipt()
{
	cout<<"\nDo you want a receipt? (y/n): ";
    char receiptChoice = getch();
    if(receiptChoice == 'y' || receiptChoice == 'Y')
	{
        cout<<"\n--- ATM RECEIPT ---\n";
        cout<<"New Balance: Rs. " << fixed << setprecision(2) << balance << "\n";
        cout<<"Thank you for using the ATM!\n";
    	cout<<"Date: "<<__DATE__<<endl<<"Time: "<<__TIME__<<endl;
    }
    getch();
}
void deposit_save()
{
	ofstream depfile("deposit.txt");
	if(depfile.is_open())
	{
		depfile<<"\n--- Transection History ---\n";
    	depfile<<"Remaining Balance: Rs. " << fixed << setprecision(2) << balance << "\n";
    	depfile<<"Date: "<<__DATE__<<endl<<"Time: "<<__TIME__<<endl;
		depfile.close();
	}
}

void deposit()
{
	double cash;
	cout<<"\nPlease enter the amount to deposit: ";
	cin>>cash;
	if(cash <= 0)
	{
		cout<<"\nSorry! we are unable to follow your request";
	}
	else
	{
		balance += cash;
		save_balance();
		deposit_receipt();
		deposit_save();
	}
}

void deposit_menu()
{
	system("cls");
	int ch;
	cout<<"\nPlease choose the following options: ";
	cout<<"\n1. Deposit Cash";
	cout<<"\n2. Exit ";
	cin>>ch;
	switch(ch)
	{
		case 1:
			deposit();
			break;
		case 2:
			options();
			break;
		default:
			cout<<"\a";
	}
}

void transection_history_w()
{
	system("cls");
	ifstream loadfile("receipt.txt");
	string line;
	while(getline(loadfile, line))
	{
		cout<<line<<endl;
	}
	loadfile.close();
    getch();
}

void transection_history_d()
{
	system("cls");
	ifstream dfile("deposit.txt");
	string line;
	while(getline(dfile, line))
	{
		cout<<line<<endl;
	}
	dfile.close();
    getch();
}

void transection_menu()
{
	system("cls");
	int opt;
	cout<<"\nPlease select one";
	cout<<"\n1. Withdrawal Transection History";
	cout<<"\n2. Deposit Transection History";
	cout<<"\n3. Exit ";
	cin>>opt;
	switch(opt)
	{
		case 1:
			transection_history_w();
			break;
		case 2:
			transection_history_d();
			break;	
		case 3:
			options();
			break;
		default:
			cout<<"\a";	
	}
}

void balance_inquiry()
{
	system("cls");
	int option;
	cout<<"\nPlease choose the following options: ";
	cout<<"\n1. Balance Inquiry";
	cout<<"\n2. Exit ";
	cin>>option;
	switch(option)
	{
		case 1:
			cout<<"\nYour Account Balance is: "<<balance<<endl;
			break;
		case 2:
			options();
			break;
		default:
			cout<<"\a";	
	}
	getch();
}

int main()
{
	start_screen();
	registration_no();
	load_balance();
	string id,pin;
	for(int i=1; i<=3; i++)
	{
		system("cls");
		user1();
		system("cls");
		cout<<"\nEnter your Account No: ";
	    cin>>id;
	    cout<<"\nEnter your PIN: ";
	    cin>>pin;
		if(i<3)
		{
			if(id==user)
			{
				if(pin==pass)
				{
					break;
				}
				else
				{
					cout<<"\nIncorrect PIN";
					system("cls");
					continue;
				}
			}
		}
		else
		{
			system("cls");
			cout<<"\n\n\n\n\n\n\n\n\n\n\t\t\t\t\tI am sorry but you are unalbe to identify yourself";
			cout<<"\n\n\n\n\t\t\t\t\tPlease contact your bank for further information";
			getch();
			return 0;
		}
	}
	options();
}
void options()
{
	int op, e=0;
	system("cls");
	cout<<"================================================================="<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|     Please press the following options as per required.       |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|  1. Withdrawal.                                               |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|  2. Deposit.                                                  |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|  3. Balance Inquiry.                                          |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|  4. Transaction History.                                      |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|  5. Exit.                                                     |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"|     Please do not press any other numbers.                    |"<<endl;
	cout<<"|                                                               |"<<endl;
	cout<<"================================================================="<<endl;
	cin>>op;
	do
	{
		switch(op)
		{
			case 1:
				showMenu();
				break;
			case 2:
				deposit_menu();
				break;
			case 3:
				balance_inquiry();
				break;
			case 4:
				transection_menu();
				break;
			case 5:
				system("cls");
				cout<<"================================================================="<<endl;
				cout<<"|                                                               |"<<endl;
				cout<<"|                   Thanks for using our ATM!!                  |"<<endl;
				cout<<"|                                                               |"<<endl;
				cout<<"================================================================="<<endl;
				break;
			default:
				cout<<"\a";
		}
	}
	while(op!=5);
	
}

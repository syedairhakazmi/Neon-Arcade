#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

//==========================
//     Mini Game Suite
//==========================

int main()
{
	// Guessing games
	int choice;
	
	// Display menu and get user's choice
	cout << setfill(' ') << setw(25)
	     << "Guessing Games" << endl
	     << setfill(' ') << setw(28)
	     << "1. Play Higher or Lower" << endl << setfill(' ') << setw(36)
	     << "2. Play paper - scissors - rock" << endl << setfill(' ') << setw(25)
	     << "3. Guess the numbers" << endl << setfill(' ') << setw(12)
	     << "4. Quit" << endl << setfill(' ') << setw(30) 
	     << "Enter your choice (1 - 4)" << endl;
	cin >> choice;
	
	if(choice == 1 || choice == 2 || choice == 3 || choice == 4)
	{
		choice = choice;	
	}
	
	// Input Validation: Check if the choice is between 1 and 4
	else
	{
		cout << "Invalid Entry" << endl
		     << setfill(' ') << setw(28)
		     << "1. Play Higher or Lower" << endl << setfill(' ') << setw(36)
	  	     << "2. Play paper - scissors - rock" << endl << setfill(' ') << setw(25)
	    	     << "3. Guess the numbers" << endl << setfill(' ') << setw(12)
	    	     << "4. Quit" << endl << setfill(' ') << setw(30) 
	    	     << "Enter your choice (1 - 4)" << endl;
		cin >> choice;
	}
	
	// Play Higher or Lower
	if(choice == 1)
	{
		srand(time(0));
		int num1 = rand();
		num1 = (num1 % 20) + 1;					// Generate a random number between 1 and 20
		int num2 = rand();
		num2 = (num2 % 20) + 1;
		
		if(num1 == num2)
		{
			num2 = rand();
			num2 = (num2 % 20) + 1;
		}
		
		cout << "First Number Generated is: " << num1 << endl
		     << "Guess the second number will be lower or higher than " << num1 << endl
		     << "Enter H for Higher and L for Lower"<<endl;
		char highlow;
		cin >> highlow;
		
		if(highlow == 'H' || highlow == 'L')
		{
			highlow = highlow;
		}
		
		else 
		{
			cout << "Invalid Entry" << endl
			     << "Enter H for Higher and L for Lower" << endl;
			cin >> highlow;
		}
		
		if(highlow == 'H')
		{
			if(num1<num2)
			{
				cout << "CONGRATULATIONS!"<< endl
			 	     << "You Win" << endl
			 	     << "Second number was: "<< num2 << endl;
			}
			
			else
			{
				cout << "OOPS!"<<endl
				     << "You Lose" << endl
				     << "Second number was: " << num2 << endl;
			}
		}
		
		else if(highlow == 'L')
		{
			if(num1>num2)
			{
				cout << "CONGRATULATIONS!" << endl
			 	     << "You Win" << endl
			 	     << "Second number was: " << num2 << endl;
			}
			
			else
			{
				cout << "OOPS!" << endl
				     << "You Lose" << endl
			             << "Second number was: "<< num2 << endl;
			}
		}
		
		else
		{
			cout << "Invalid Entry" << endl;
		}
	}
	
	// Play paper-scissors-rock
	else if(choice == 2)
	{
		
		srand(time(0));
		int num1;
		num1 = rand();
		num1 = (num1 % 3) + 1;  	// Generate a random number betwen 1 and 3
		
		cout << "Enter P for Paper"<< endl
		     << "S for Scissors" << endl
		     << "R for Rock" << endl;
		char psr;
		cin >> psr;
		
		// Input Validation: Check if the input is 'P', 'S', or 'R'
		if(psr == 'P' || psr == 'S' || psr == 'R')
		{
			psr = psr;
		}
	
		else 
		{
			cout << "Invalid Entry" << endl
			     << "Enter P for Paper" << endl
			     << "S for Scissors" << endl
			     << "R for Rock" << endl;
			cin >> psr;
		}
		if(psr == 'P')
		{
			psr = 1;
		}	
		
		else if(psr == 'S')
		{
			psr = 2;
		}
	
		else if(psr == 'R')
		{
			psr = 3;
		}
		
		else
		{
			cout<<"Error_Wrnog Input"<< endl;
		}
		
		if(num1 == 1 && psr == 2)	
		{
			cout << "You won" << endl
			     << "Computer chose P" << endl;
		}
			
		else if(num1 == 1 && psr == 3)
		{
			cout << "You won" << endl
			     << "Computer chose P" << endl;;
		}
		
		else if(num1 == 2 && psr == 1)
		{
			cout << "You lose" << endl
			     << "Computer chose S" << endl;;
		}
		
		else if(num1 == 2 && psr == 3)
		{
			cout << "You won" << endl
			     << "Computer chose S" << endl;;
		}
		
		else if(num1 == 3 && psr == 1)
		{
			cout << "You lose" << endl
			     << "Computer chose R" << endl;;
		}
		
		else if(num1 == 3 && psr == 2)
		{
			cout << "You lose" << endl
			     << "Computer chose R" << endl;;
		}
		
		else
		{
			cout << "It's a Tie" << endl;
		}
	
	}
	
	// Guess the numbers
	else if(choice == 3)
	{
		srand(time(0));
		int num1 = rand();
		num1 = (num1 % 9) + 0;   // Generate a random number between 0 and 9
		int num2 = rand();
		num2 = (num2 % 9) + 0;   // Generate a random number between 0 and 9
		int num3 = rand();
		num3 = (num3 % 9) + 0;   // Generate a random number between 0 and 9
		
		if( num1 == num2 || num1 == num3 || num2 == num3)
		num1 = rand() % 10;
		num2 = rand() % 10;
		num3 = rand() % 10;
		
		cout << "Check here" << endl
			     << "Random numbers generated were " << num1 << "," << num2 
			     << "," << num3 << endl;
		cout << "Guess 3 numbers" << endl
		     << "Note the Numbers should be from 0 to 9" << endl;
		     
		int numb1, numb2, numb3;
		cin >> numb1 >> numb2 >> numb3;
		
		
		
		// Input Validation for numb1, numb2, numb3
		if((numb1 < 0 && numb1 > 9) || (numb2 < 0 && numb2 > 9) || (numb3 < 0 && numb3 > 9))
		{
			cout << "Invalid Entry. Numbers must lie in the range from 0 to 9."
			     << "Guess 3 numbers" << endl
		             << "Note the Numbers should be from 0 to 9" << endl;
		        cin >> numb1 >> numb2 >> numb3;
		}
		
		if((num1 == numb1) && (num2 == numb2) && (num3 == numb3))
		{
			cout << "All three Numbers are Matching In Exact Order" << endl
			     << "Random numbers generated were " << num1 << "," << num2 
			     << "," << num3 << endl;	
		}
	
		else if((num1 == numb1) || (num1 == numb2) || (num1 == numb3) || (num2 == numb1) || (num2 == numb2) || (num2 == numb3) || (num3 == numb1) || (num3 == numb2) || (num3 == numb3))
		{
			if((num2 == numb1) || (num2 == numb2) || (num2 == numb3))
			{
				if((num3 == numb1) || (num3 == numb2) || (num3 == numb3))
				{
					cout << "All three Numbers are Matching but are not in same order" << endl
					     << "Random numbers generated were " << num1 << "," << num2 
			                     << "," << num3 << endl;
				}
				
				else
				{
					cout << "Two Numbers are Matching" << endl
					     << "Random numbers generated were " << num1 << "," << num2 
			                     << "," << num3 << endl;
				}	
			}
			
			else
			{
				cout << "One Number is Matching" << endl
				     << "Random numbers generated were " << num1 << "," << num2 
			             << "," << num3 << endl;
			}			
		}
	
		else
		{
			cout << "No Matches at All" << endl
			     << "Random numbers generated were " << num1 << "," << num2 
			     << "," << num3 << endl;
		}
	}
	
	// Quit
	else if(choice == 4)
	{
	
	}
	
	else
	{
		cout << "Invalid Input" << endl;
	}
			
	return 0;
}

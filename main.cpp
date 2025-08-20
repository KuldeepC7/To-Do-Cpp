#include <stdlib.h>
#include <iostream>
#include <iomanip>
#include <Windows.h>
#include "mysql_connection.h"
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>


using namespace std;
using namespace sql;


const string server = "tcp://localhost:3306";
const string username = "root";
const string password = "5777";
const string database_name = "time_table";


void waiting_time_2()
{
	Sleep(2000);
}
void waiting_time_1()
{
	Sleep(1000);
}


class time_table
{
private:
	Driver* driver;
	Connection* con;
	Statement* stmt = nullptr;
	PreparedStatement* pstmt = nullptr;
	string table_name;

public:
	time_table()
	{
		try
		{
			driver = get_driver_instance();
			con = driver->connect(server, username, password);
		}
		catch (SQLException e)
		{
			cout << "Could not connect to Server. Error message: " << e.what() << endl;
			system("pause");
			exit(1);
		}

		try
		{
			con->setSchema(database_name);
		}
		catch (SQLException e)
		{
			cout << "Could not connect to the Database. Error message: " << e.what() << endl;
			system("pause");
			exit(1);
		}
	}
	~time_table()
	{
		con->close();
		delete con;
		delete stmt;
		delete pstmt;
	}
	void user_registration();
	bool user_login();
	void assign_new_task();
	void del();
	void update_time_table();
	void see();
};

void time_table::user_registration()
{
	cin.ignore();
	string NAME, PASSWORD, USERNAME;
	cout << "\n\nNew User Registration :)\n\n";
	cout << "Enter Your Name : ";
	getline(cin, NAME);
	cout << "Enter username : ";
	getline(cin, USERNAME);
	cout << "Enter Password : ";
	getline(cin, PASSWORD);
	try
	{
		pstmt = con->prepareStatement("INSERT INTO users(name, username, password) VALUES(?,?,?)");
		pstmt->setString(1, NAME);
		pstmt->setString(2, USERNAME);
		pstmt->setString(3, PASSWORD);
		pstmt->execute();

		cout << "\nCreating Your Account.....\n";
		waiting_time_2();
		cout << "\nUser Registration Successfull :)";
		table_name = USERNAME;

		stmt = con->createStatement();
		stmt->execute("create table " + USERNAME + "(preference int(3) auto_increment primary key, time_stamp varchar(15), task varchar(500))");

	}
	catch (SQLException e)
	{
		cout << "\nUser Registration Failed. \nError message : " << e.what() << endl;
		system("pause");
		exit(1);
	}
}

bool time_table::user_login()
{
	cin.ignore();
	string password_check, username_check;
	string NAME, USERNAME, PASSWORD;
	bool loginSuccessful = false;

	cout << "\n\nUser Login :)\n\n";
	cout << "Enter username : ";
	getline(cin, username_check);
	cout << "Enter Password : ";
	getline(cin, password_check);

	try
	{
		stmt = con->createStatement();
		ResultSet* res = stmt->executeQuery("SELECT * FROM users");

		while (res->next())
		{
			NAME = res->getString("name");
			USERNAME = res->getString("username");
			PASSWORD = res->getString("password");

			if (username_check == USERNAME && password_check == PASSWORD)
			{
				table_name = USERNAME;
				cout << "\nLogging in into your Account :)";
				waiting_time_2();
				cout << "\nLogin Successful :)" << endl;
				loginSuccessful = true;
				break;
			}
		}

		if (!loginSuccessful)
		{
			cout << "\nLogin Failed. \n! Incorrect Username or Password :(" << endl;
		}

		delete res;
	}
	catch (SQLException e)
	{
		cout << "\nLogin Failed :(\nError message : " << e.what() << endl;
		system("pause");
		exit(1);
	}

	return loginSuccessful;
}

void time_table::assign_new_task()
{
	cin.ignore();
	string time_stamp, task;
	cout << "\nAssigning New task :)\n\n";
	cout << "Enter Time : ";
	getline(cin, time_stamp);
	cout << "Enter Task : ";
	getline(cin, task);

	try
	{
		pstmt = con->prepareStatement("insert into " + table_name + "(time_stamp,task) values(?,?)");
		pstmt->setString(1, time_stamp);
		pstmt->setString(2, task);
		pstmt->execute();

		cout << "\n\nTask added Successfully :)";
	}
	catch (SQLException e)
	{
		cout << "\n\nTask Assigning Failed :(\nError Message : " << e.what() << endl;
		system("pause");
		exit(1);
	}
}

void time_table::del()
{
	cin.ignore();
	int ch;
	string t;
	cout << "\nDelete Tasks : \n" << endl;
	cout << "\nChoices : \nPress 1 - Delete All Task\nPress 2 - Delete Single Task" << endl;
	cout << "\nEnter Choice : ";
	cin >> ch;
	cin.ignore();

	try
	{
		switch (ch)
		{
		case 1:
		{
			cout << "\nDeleting Time-Table (All Task).....\n" << endl;

			pstmt = con->prepareStatement("TRUNCATE TABLE " + table_name);
			pstmt->execute();
			Sleep(4000);
			cout << "\nTime-Table Deleted Successfully :)" << endl;
			cout << "=======================================================================================";
			break;
		}
		case 2:
		{
			cout << "\nEnter Task name or Time : ";
			getline(cin, t);
			pstmt = con->prepareStatement("DELETE FROM " + table_name + " WHERE time_stamp = \'" + t + "\' or task = \'" + t + "\'");

			int rowsAffected = pstmt->executeUpdate();
			if (rowsAffected > 0) {
				cout << "\nTask Deleted Successfully :)" << endl;
			}
			else {
				cout << "\nNo matching tasks found for deletion." << endl;
			}
			cout << "=======================================================================================";
			break;
		}
		default:
			cout << "\nPress a valid key :(" << endl;
			break;
		}

	}
	catch (SQLException e)
	{
		cout << "\n\nTask Deletion Failed :(\nError Message : " << e.what() << endl;
		system("pause");
		exit(1);
	}
}

void time_table::see()
{
	int option, new_option;
	cout << "\nSee Your Time Table :)" << endl;
	cout << "\n\nOptions : " << endl;
	cout << "Press 1 - See full Time-Table\nPress 2 - See Specific Task" << endl;
	cout << "Press 3 - See All Tasks\nPress 4 - See only Time information" << endl;
	cout << "\nPress 0 - Out from Show Option" << endl;
	cout << "\nSelect Option : ";
	cin >> option;
	cin.ignore();
	try
	{
		ResultSet* res;
		switch (option)
		{
		case 0:
		{
			break;
		}
		case 1:
		{
			cout << "\nShowing full Time-Table :)";
			res = stmt->executeQuery("select * from " + table_name);

			cout << "\n\nIn Which Format Do you want your Time-Table" << endl;
			cout << "\n1 - Simple Format\n2 - Simple Format with Vertical Padding\n3 - Simple Format with Horizontal Padding\n4 - Table Format";
			cout << "\n5 - Table Format with Vertical Padding\n6 - Table Format with Horizontal Padding\n7 - Table with Double Line";
			cout << "\n8 - Simple Sequenced Format\n9 - Simple Sequenced Format with Vertical Padding\n10 - Simple Sequenced Format Extra Horizontal Padding";

			cout << "\n\nSelect Your Choice : ";
			cin >> new_option;
			cin.ignore();
			if (new_option == 1)
			{
				cout << "\n\nShowing in Simple Format : \n";
				while (res->next())
				{
					cout << "\nPreference : " << res->getInt("preference");
					cout << "\nTime : " << res->getString("time_stamp");
					cout << "\nTask : " << res->getString("task") << endl;
				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 2)
			{
				cout << "\n\nShowing in Simple Format with Vertical Padding : ";
				while (res->next())
				{
					cout << "\n                      Preference    :    " << res->getInt("preference");
					cout << "\n                      Time          :    " << res->getString("time_stamp");
					cout << "\n                      Task          :    " << res->getString("task") << endl;
				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 3)
			{
				cout << "\n\nShowing in Simple Format with Vertical Padding : ";
				while (res->next())
				{
					cout << "\n                      Preference    :    " << res->getInt("preference");
					cout << "\n                      Time          :    " << res->getString("time_stamp");
					cout << "\n                      Task          :    " << res->getString("task") << "\n\n\n";
				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 4)
			{
				cout << "\n\nShowing in Table Format : ";
				cout << "\n\nPreference\t\t|\t\tTime\t\t|\t\tTask";
				cout << "\n------------------------------------------------------------------------------------------------------------------------";

				while (res->next())
				{
					cout << "\n" << res->getInt("preference");
					cout << "\t\t\t|\t" << res->getString("time_stamp");
					cout << "\t\t|\t" << res->getString("task") << endl;
					cout << "\n------------------------------------------------------------------------------------------------------------------------";
				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 5)
			{
				cout << "\n\nShowing in Table Format with Vertical Padding : ";
				cout << "\n\nPreference\t\t\t|\t\t\tTime\t\t\t|\t\t\tTask";
				cout << "\n------------------------------------------------------------------------------------------------------------------------";

				while (res->next())
				{
					cout << "\n" << res->getInt("preference");
					cout << "\t\t\t\t|\t\t" << res->getString("time_stamp");
					cout << "\t\t\t|\t\t" << res->getString("task") << endl;
					cout << "\n------------------------------------------------------------------------------------------------------------------------";

				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 6)
			{
				cout << "\n\nShowing in Table Format with Horizontal Padding : ";
				cout << "\n\nPreference\t|\t\tTime\t\t|\t\tTask";
				cout << "\n------------------------------------------------------------------------------------------------------------------------";

				while (res->next())
				{
					cout << "\n\n" << res->getInt("preference");
					cout << "\t\t|\t\t" << res->getString("time_stamp");
					cout << "\t\t|\t\t" << res->getString("task") << endl;
					cout << "\n\n------------------------------------------------------------------------------------------------------------------------";

				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 7)
			{
				cout << "\n\nShowing in Table Format with Double Line : ";
				cout << "\n\nPreference\t||\t\tTime\t\t||\t\tTask";
				cout << "\n------------------------------------------------------------------------------------------------------------------------";
				cout << "\n------------------------------------------------------------------------------------------------------------------------";

				while (res->next())
				{
					cout << "\n" << res->getInt("preference");
					cout << "\t\t||\t\t" << res->getString("time_stamp");
					cout << "\t\t||\t\t" << res->getString("task") << endl;
					cout << "\n------------------------------------------------------------------------------------------------------------------------";
					cout << "\n------------------------------------------------------------------------------------------------------------------------";
				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 8)
			{
				cout << "\n\nShowing in Simple Sequenced Format : ";
				while (res->next())
				{
					cout << "\n -------------------------------------------------------------";
					cout << "\n  Preference  :   " << res->getInt("preference");
					cout << "\n  Time        :   " << res->getString("time_stamp");
					cout << "\n  Task        :   " << res->getString("task") << endl;
				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 9)
			{
				cout << "\n\nShowing in Simple Sequenced Format with Vertical Padding : ";
				while (res->next())
				{
					cout << "\n ---------------------------------------------------------------------------------------------------------------------------";
					cout << "\n" << setw(80) << "Preference   :  " << res->getInt("preference");
					cout << "\n" << setw(80) << "Time         :  " << res->getString("time_stamp");
					cout << "\n" << setw(80) << "Task         :  " << res->getString("task") << endl;

				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 10)
			{
				cout << "\n\nShowing in Table Format with Horizontal Padding : ";
				while (res->next())
				{
					cout << "\n\n\n" << setw(20) << "Preference   :  " << res->getInt("preference");
					cout << "\n" << setw(20) << "Time         :  " << res->getString("time_stamp");
					cout << "\n" << setw(20) << "Task         :  " << res->getString("task") << endl;
					cout << "\n\n\n ---------------------------------------------------------------------------------------------------------------------------";
				}
				cout << setw(120) << "\n=======================================================================================";
				break;
			}
			else if (new_option == 0)
			{
				break;
			}
			else
			{
				cout << "\nPress Correct Key :(";
			}
			delete res;
			break;
		}
		case 2:
		{
			string hp;
			cout << "\nShowing Specific Task :)";
			cout << "\nEnter Time or Task : ";
			getline(cin, hp);
			res = stmt->executeQuery("select * from " + table_name + " where time_stamp = \'" + hp + "\' or task = \'" + hp + "\'");
			while (res->next())
			{
				cout << setw(80) << "\nPreference : " << res->getInt("preference");
				cout << setw(80) << "\nTime : " << res->getString("time_stamp");
				cout << setw(80) << "\nTask : " << res->getString("task") << endl;
			}
			cout << setw(120) << "\n=======================================================================================";
			delete res;
			break;
		}
		case 3:
		{
			int i = 1;
			cout << "\nShowing All Tasks :)" << endl;
			res = stmt->executeQuery("select task from " + table_name);
			while (res->next())
			{
				cout << "\nTask " << i << " : " << res->getString("task") << endl;
				i++;
			}
			cout << setw(120) << "\n=======================================================================================";
			delete res;
			break;
		}
		case 4:
		{
			int i = 1;
			cout << "\nShowing Time :)" << endl;
			res = stmt->executeQuery("select time_stamp from " + table_name);
			while (res->next())
			{
				cout << "\nTime " << i << " : " << res->getString("time_stamp");
				i++;
			}
			cout << setw(120) << "\n=======================================================================================";
			delete res;
			break;
		}
		default:
			cout << "\nPress a valid key :(" << endl;
		}
	}
	catch (SQLException e)
	{
		cout << "\nFailed showing Task :(\nError Message : " << e.what();
		system("pause");
		exit(1);
	}
}

void time_table::update_time_table()
{
	cin.ignore();
	int opt, pref;
	string new_time;
	string new_task;

	cout << "\nModifying Time-Table : \n";
	cout << "\nModify Option : \nPress 1. - for modify Time\nPress 2. - for Modify Task\n\nPress 0. - for Out from Update Option\n\nSelect Option : ";
	cin >> opt;
	cout << "\nEnter Preference of Time/Task, which you want to Modify : ";
	cin >> pref;
	cin.ignore();
	try
	{
		switch (opt)
		{
		case 0:
		{
			break;
		}
		case 1:
		{
			cout << "Enter New Time : ";
			getline(cin, new_time);
			pstmt = con->prepareStatement("UPDATE " + table_name + " SET time_stamp = ? WHERE preference = ?");
			pstmt->setString(1, new_time);
			pstmt->setInt(2, pref);
			break;
		}
		case 2:
		{
			cout << "\n\nEnter New Task : ";
			getline(cin, new_task);
			pstmt = con->prepareStatement("UPDATE " + table_name + " SET task = ? WHERE preference = ?");
			pstmt->setString(1, new_task);
			pstmt->setInt(2, pref);
			break;
		}
		default:
		{
			cout << "\nPress Correct Key :(";
		}
		}
		int rowsAffected = pstmt->executeUpdate();
		con->commit();

		if (rowsAffected > 0) {
			cout << "\nTime-Table Updated Successfully :)" << endl;
		}
		else {
			cout << "\nTime-Table Not Updated." << endl;
		}
	}
	catch (sql::SQLException e)
	{
		cout << "\nCould not Update Time-Table\nError Message : " << e.what() << endl;
		system("pause");
		exit(1);
	}
}


int main()
{
	int option = 1, option2 = 1, opt = 1;
	int n = 1;
	cout << "------------------------------------------------------------------------------------------------------------------------------------------------------------\n";
	cout << setw(94) << "Time Table Maker" << endl;
	cout << "\n------------------------------------------------------------------------------------------------------------------------------------------------------------\n";

	while (option != 0)
	{
		time_table t;
		cout << "\n\nOptions : \n\n";
		cout << "Press 1 - Create Account" << endl;
		cout << "Press 2 - Login into your Account" << endl;
		cout << "\nPress 0 - Exit Program" << endl;
		cout << "\nEnter Your Choice : ";
		cin >> option;

		switch (option)
		{
		case 0:
		{
			cout << "\n\nThank You for using our Software. :)\nVisit Again :)\n\n\n";
			break;
		}
		case 1:
		{
			t.user_registration();
			waiting_time_2();
			while (option2 != 0)
			{
				cout << "\n\nPress 1 - Assign New task into your Time-Table";
				cout << "\nPress 0 - Logout from your Account";
				cout << "\n\nSelect Option : ";
				cin >> option2;

				if (option2 == 1)
				{
					t.assign_new_task();
				}
				else if (option2 == 0)
				{
					cout << "\n\nLogging Out from your Account :)";
					cout << setw(120) << "\n=======================================================================================";
					waiting_time_2();
					break;
				}
				else
				{
					cout << "Select Correct Option :(";
				}
			}
			option2 = 1;
			break;
		}
		case 2:
		{
			bool loginSuccessful = t.user_login();
			if (!loginSuccessful)
			{
				cout << "\nPlease try again.";
				break;
			}
			waiting_time_2();
			while (option2 != 0)
			{
				cout << "\n\nWhat do you want to do : " << endl;
				cout << "\nPress 1 - Assign New Task" << endl;
				cout << "Press 2 - Show Time-Table" << endl;
				cout << "Press 3 - Update Time-Table" << endl;
				cout << "Press 4 - Delete Time-Table" << endl;
				cout << "\nPress 0 - Logout" << endl;
				cout << "\nEnter Your Choice : ";
				cin >> option2;
				if (option2 == 1)
				{
					t.assign_new_task();
				}
				else if (option2 == 2)
				{
					while (opt != 0)
					{
						t.see();
						cout << "\nPress 1 to enter again in Show Option\nPress 0 to go back: ";
						cin >> opt;
					}
				}
				else if (option2 == 3)
				{
					t.update_time_table();
				}
				else if (option2 == 4)
				{
					t.del();
				}
				else if (option2 == 0)
				{
					cout << "\n\nLogging Out from your Account :)";
					waiting_time_2();
					break;
				}
				else
				{
					cout << "Select Correct Option :(";
				}
			}
			break;
		}
		default:
		{
			cout << "Select Correct Option :(";
		}
		}
	}
	system("pause");
	exit(1);
	return 0;
}
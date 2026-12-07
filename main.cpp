// Naredi da lahko narediš table v databasih, glej line 119

#include <iostream>
#include <vector>
using namespace std;

// naredi razred baza

class command
{
public:
    string theCommand;
    vector<string> parameters;

    command(string input)
    {
        size_t index = 0;
        size_t n = input.length();

        while (index < n and input[index] == ' ')
            index++;

        while (index < n and input[index] != ' ')
        {
            theCommand += input[index++];
        }

        while (index < n)
        {
            while (index < n and input[index] == ' ')
                index++;
            if (index >= n)
                break;

            string parameter;
            while (index < n and input[index] != ' ')
            {
                parameter += input[index++];
            }

            parameters.push_back(parameter);
        }
    }
};

class row
{
public:
    string content;
};

class column
{
public:
    string name;
    string type;
    vector<row> rows;
};

class table
{
public:
    string name;
    vector<column> columns;
};

class database
{
public:
    string name;
    vector<table> tables;

    database(string input)
    {
        name = input;
    }
};

class subp
{
public:
    vector<database> databases;
    string dbInUse = "";
};

int main()
{

    subp lulek;

    string inputCommand = "";
    string parameter;

    while (inputCommand != "exit")
    {

        cout << endl
             << lulek.dbInUse << ":";

        getline(cin, inputCommand);

        command newCommand(inputCommand);

        // create command

        if (newCommand.theCommand == "create")
        {

            // create database
            if (newCommand.parameters[0] == "db")
            {
                string dbName = newCommand.parameters[1];

                database newDb(dbName);
                lulek.databases.push_back(newDb);

                cout << "created " << newDb.name << endl;
            }

            if (newCommand.parameters[0] == "table")
            {
                if (lulek.dbInUse == "")
                {
                    cout << "error: no database in use";
                }

                else
                {
                }
            }

            else
            {
                cout << "syntax error" << endl;
            }
        }

        // switch command
        else if (newCommand.theCommand == "sw")
        {

            if (newCommand.parameters[0] == ".")
            {
                lulek.dbInUse = "";
            }

            else
            {
                bool databaseFound = false;

                for (int i = 0; i < lulek.databases.size(); i++)
                {
                    if (newCommand.parameters[0] == lulek.databases[i].name)
                    {
                        databaseFound = true;
                    }
                }

                if (databaseFound)
                {
                    cout << "switched to " << newCommand.parameters[0] << endl;
                    lulek.dbInUse = newCommand.parameters[0];
                }

                else
                {
                    cout << "database not found." << endl;
                }
            }
        }

        else
        {
            cout << "syntax error" << endl;
        }
    }
}

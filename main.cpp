
#include <iostream>
#include <vector>
#include <string>
#include <bits/stdc++.h> // Za round()
#include <fstream>
#include <optional>
using namespace std;

class command
{
public:
    string theCommand;
    vector<string> parameters;
    vector<string> bracketParameters;

    command(string input)
    {
        int index = 0;
        int inLength = input.length();

        while (index < inLength and input[index] == ' ' and input[index] == ',')
        {
            index++;
        }

        while (index < inLength and input[index] != ' ')
        {
            theCommand += input[index++];
        }

        while (index < inLength)
        {
            while (index < inLength and input[index] == ' ')
            {
                index++;
            }

            if (index >= inLength)
                break;

            string parameter;

            while (index < inLength and input[index] != ' ')
            {
                if (input[index] == '(')
                {
                    while (input[index] != ')')
                    {
                        parameter += input[index++];
                    }
                }

                else
                {
                    parameter += input[index++];
                }
            }

            parameters.push_back(parameter);
        }

        for (int i = 0; i < parameters.size(); i++)
        {
            if (parameters[i][0] == '(' and parameters[i][parameters[i].length() - 1] == ')')
            {

                for (int a = 1; a < parameters[i].length(); a++)
                {

                    while (a < parameters[i].length() and parameters[i][a] == ' ')
                    {
                        a++;
                    }

                    string bracketParameter;

                    while (parameters[i][a] != ' ' and parameters[i][a] != ')' and parameters[i][a] != ',')
                    {
                        bracketParameter += parameters[i][a];
                        a++;
                    }

                    bracketParameters.push_back(bracketParameter);
                }
            }
        }
    }
};

class row
{
public:
    string contentStr;
    int contentInt;
};

class column
{
public:
    string name;
    string type;
    vector<row> rows;

    int serialStart = 1;
    int serialIncrease = 1;

    column(string nameIn, string typeIn)
    {
        name = nameIn;
        type = typeIn;
    }
};

class table
{
public:
    string name;
    vector<column> columns;
    int tableInUse;
    int primaryKeyIndex;
    vector<int> foreignKeys;
    vector<string> refTablesFK;
    vector<string> refByTablesFk;

    table(string nameIn, vector<column> columnsIn)
    {
        name = nameIn;
        columns = columnsIn;
    }
};

class database
{
public:
    int id;
    string name;
    vector<table> tables;

    database(string input, int idIn)
    {
        name = input;
        id = idIn;
    }
};

class subp
{
public:
    vector<database> databases;
    int dbInUseId;
    string dbInUseName = "";
};

vector<column> getColumns(string inputCommand);
table tableAfterInsertion(string inputssCommand, table &tableInUse);
void printTable(table &tableInUse);
void alarm(string type);
void debug(string message);
void load(subp *lulek);
bool save(subp *lulek);
vector<string> getColumnsAlterRm(string inputCommand);
table printIf(table *tableInUse, string tableMentioned, string conditionType, column *columnInUse, string conditionStr, int columnIndex, string operatorStr);
void ifStatementMakeTable(table *tableInUse, table &newTable, int i);
void serialConfig(table *newTable);
int findTable(database dbForSearching, string tableForSearching);
int findColumn(table tableForSearching, string columnForSearching);

int main()
{
    subp lulek;
    lulek.dbInUseId = 0;
    database none("none", 0);

    lulek.databases.push_back(none);

    string inputCommand = "";
    string parameter;
    int totalVrsticeLength = 0;
    bool alarmSprožen = false;
    bool savedLatest = true;

    cout << "Do you want to load the database from file? (Y/n)" << endl;
    string loadChoice;
    getline(cin, loadChoice);

    if (loadChoice == "")
        loadChoice = "y";

    if (loadChoice == "y" or loadChoice == "Y")
    {
        load(&lulek);
    }

    else if (loadChoice == "n" or loadChoice == "N")
    {
        cout << "ok" << endl;
    }

    else
    {
        cout << "Are u retarded?";
    }

    loadChoice = "";

    while (inputCommand != "amen" and inputCommand != "exit")
    {
        database &dbInUse = lulek.databases[lulek.dbInUseId];

        cout << endl
             << lulek.dbInUseName << ":";

        getline(cin, inputCommand);

        command newCommand(inputCommand);

        // create command

        if (newCommand.theCommand == "bogustvari" or newCommand.theCommand == "create")
        {

            // create database
            if (newCommand.parameters[0] == "db")
            {
                string dbName = newCommand.parameters[1];

                database newDb(dbName, lulek.databases.size());
                lulek.databases.push_back(newDb);

                cout << "created " << newDb.name << endl;
            }

            else if (newCommand.parameters[0] == "table")
            {
                bool includesSerial = false;
                if (dbInUse.name == "none")
                {
                    alarm("no db in use");
                    alarmSprožen = true;
                }

                else if (newCommand.parameters.size() > 3)
                {
                    alarm("too many parameters");
                    alarmSprožen = true;
                }

                else if (newCommand.parameters[1][0] == '(')
                {
                    alarm("syntax");
                    alarmSprožen = true;
                }

                for (int i = 0; i < dbInUse.tables.size(); i++)
                {
                    if (newCommand.parameters[1] == dbInUse.tables[i].name)
                    {
                        alarm("table already exists in db");
                        alarmSprožen = true;
                        break;
                    }
                }

                if (!alarmSprožen)
                {

                    table newTable(newCommand.parameters[1], getColumns(inputCommand));

                    // Temporary alarm zato ker še serial ni good

                    for (int i = 0; i < newTable.columns.size(); i++)
                    {
                        if (newTable.columns[i].type == "serial" and i != 0)
                        {
                            alarm("serial type must be only in the first column (ne sprašuj zakaj)");
                            alarmSprožen = true;
                        }
                    }

                    if (newTable.columns[0].type == "serial")
                    {
                        includesSerial = true;
                    }

                    if (!alarmSprožen and includesSerial)
                    {
                        string serialChoice;

                        cout << "Do you want to costumuse serial? y/N" << endl;
                        getline(cin, serialChoice);

                        if (serialChoice == "n" or serialChoice == "N" or serialChoice == "")
                        {
                            cout << "Okay, serial can be costumised with serialconfig before the first insertion." << endl;
                        }

                        else if (serialChoice == "y" or serialChoice == "Y")
                        {
                            cout << endl;
                            serialConfig(&newTable);
                        }

                        else
                        {
                            cout << "u retarded" << endl;
                        }
                    }

                    if (!alarmSprožen)
                    {
                        dbInUse.tables.push_back(newTable);

                        cout << "created table: " << newTable.name << endl;
                    }
                }
            }

            else
            {
                alarm("syntax");
                alarmSprožen = true;
            }

            if (!alarmSprožen)
                savedLatest = false;
        }

        // switch command
        else if (newCommand.theCommand == "sw")
        {

            if (newCommand.parameters[0] == ".")
            {
                lulek.dbInUseName = "";
                lulek.dbInUseId = 0;
            }

            else
            {
                bool databaseFound = false;

                // Iskanje baze
                for (int i = 0; i < lulek.databases.size(); i++)
                {
                    if (newCommand.parameters[0] == lulek.databases[i].name)
                    {
                        databaseFound = true;
                        lulek.dbInUseId = i;
                    }
                }

                if (databaseFound)
                {
                    cout << "switched to " << newCommand.parameters[0] << endl;
                    lulek.dbInUseName = newCommand.parameters[0];
                }

                else
                {
                    alarm("database not found");
                    alarmSprožen = true;
                }
            }
        }
        else if (newCommand.theCommand == "bogpokazi" or newCommand.theCommand == "print")
        {
            if (newCommand.parameters.size() > 0 && newCommand.parameters[0] == "db")
            {
                cout << endl
                     << "---" << dbInUse.name << "---" << endl
                     << endl;

                // Za vsak table ki je v bazi
                for (int i = 0; i < dbInUse.tables.size(); i++)
                {
                    printTable(dbInUse.tables[i]);
                }
            }

            else if (newCommand.parameters.size() == 2 && newCommand.parameters[0] == "table")
            {
                bool tabelaNajdena = false;

                // Iscemo tabelo z tem imenom
                for (int i = 0; i < dbInUse.tables.size(); i++)
                {
                    if (dbInUse.tables[i].name == newCommand.parameters[1])
                    {
                        printTable(dbInUse.tables[i]);
                        tabelaNajdena = true;
                        break;
                    }
                }

                if (tabelaNajdena == false)
                {
                    alarm("tabela ne obstaja");
                    alarmSprožen = true;
                }
            }

            else if (newCommand.parameters.size() == 4 and newCommand.parameters[0] == "column")
            {
                vector<string> columnsToShow;
                vector<column> newTableColumns;
                string columnToShow = "";

                bool tableFound = false;
                bool columnFound = false;
                table *currentTable;

                for (int i = 0; i < dbInUse.tables.size() and !tableFound; i++)
                {
                    if (newCommand.parameters[3] == dbInUse.tables[i].name)
                    {
                        tableFound = true;
                        currentTable = &dbInUse.tables[i];
                    }
                }

                if (tableFound)
                {

                    // Dajanje columnov ki jih hoče uporabnik v vector
                    for (int i = 1; i < newCommand.parameters[1].length(); i++)
                    {

                        if (newCommand.parameters[1][i] == ',' or newCommand.parameters[1][i] == ')')
                        {
                            if (newCommand.parameters[1][i] == ',')
                            {
                                i++;
                            }
                            columnsToShow.push_back(columnToShow);
                            columnToShow = "";
                        }

                        else
                        {
                            columnToShow += newCommand.parameters[1][i];
                        }
                    }

                    for (int i = 0; i < columnsToShow.size() and !alarmSprožen; i++)
                    {
                        for (int a = 0; a < currentTable->columns.size() && !columnFound; a++)
                        {

                            if (columnsToShow[i] == currentTable->columns[a].name)
                            {
                                columnFound = true;
                                newTableColumns.push_back(currentTable->columns[a]);
                            }
                        }

                        if (!columnFound)
                        {
                            alarm("Column not found in table");
                            alarmSprožen = true;
                        }

                        columnFound = false;
                    }

                    if (!alarmSprožen)
                    {
                        table newTable(currentTable->name, newTableColumns);
                        printTable(newTable);
                        savedLatest = false;
                    }
                }
            }

            else if (newCommand.parameters.size() == 4 and newCommand.parameters[2] == "if")
            {
                vector<string> *bracketParams = &newCommand.bracketParameters;
                string tableMentioned = newCommand.parameters[1];

                // expected: column op value [and/or column op value]...
                if (!alarmSprožen and bracketParams->size() % 4 != 3)
                {
                    alarm("syntax error, incomplete condition");
                    alarmSprožen = true;
                }

                table *originalTable = nullptr;

                for (int i = 0; i < dbInUse.tables.size(); i++)
                {
                    if (tableMentioned == dbInUse.tables[i].name)
                    {
                        originalTable = &dbInUse.tables[i];
                        break;
                    }
                }

                if (!alarmSprožen and originalTable == nullptr)
                {
                    alarm("table not found");
                    alarmSprožen = true;
                }

                optional<table> resultTable;
                vector<table> tablesForOr;

                for (int i = 0; i < bracketParams->size() and !alarmSprožen; i += 4)
                {
                    string columnName = (*bracketParams)[i];
                    string op = (*bracketParams)[i + 1];
                    string value = (*bracketParams)[i + 2];
                    string link = i == 0 ? "" : (*bracketParams)[i - 1];

                    if (i > 0 and link != "and" and link != "or")
                    {
                        alarm("syntax error, expected and/or");
                        alarmSprožen = true;
                        break;
                    }

                    bool isString = !value.empty() and value[0] == '"';
                    string conditionType = isString ? "strType" : "intType";

                    if (isString)
                    {
                        if (value.length() < 2 or value.back() != '"')
                        {
                            alarm("syntax error, missing closing narekovaj");
                            alarmSprožen = true;
                            break;
                        }
                        value = value.substr(1, value.length() - 2);
                    }
                    else if (value.empty() or value.find_first_not_of("0123456789") != string::npos)
                    {
                        alarm("syntax error, invalid number");
                        alarmSprožen = true;
                        break;
                    }

                    table *tableInUse = originalTable;

                    if (link == "or")
                        tablesForOr.push_back(resultTable.value()); // save the finished group
                    else if (link == "and")
                        tableInUse = &resultTable.value(); // keep narrowing

                    column *columnInUse = nullptr;
                    int columnIndex = -1;

                    for (int c = 0; c < tableInUse->columns.size(); c++)
                    {
                        if (columnName == tableInUse->columns[c].name)
                        {
                            columnInUse = &tableInUse->columns[c];
                            columnIndex = c;
                            break;
                        }
                    }

                    if (columnInUse == nullptr)
                    {
                        alarm("column not found");
                        alarmSprožen = true;
                        break;
                    }

                    if (!isString and columnInUse->type != "int" and columnInUse->type != "serial")
                    {
                        alarm("logical error, cannot compare non int column to int condition (you probably forgor the narekovaj)");
                        alarmSprožen = true;
                    }
                    else if (isString and columnInUse->type != "string")
                    {
                        alarm("logical error, cannot compare non string column to string condition");
                        alarmSprožen = true;
                    }
                    else if (isString and op != "=" and op != "!=")
                    {
                        alarm("logical error, cannot compare string with anything but = or !=");
                        alarmSprožen = true;
                    }

                    if (alarmSprožen)
                        break;

                    resultTable.emplace(printIf(tableInUse, tableMentioned, conditionType, columnInUse,
                                                value, columnIndex, op));
                }

                // merge the "or" groups, skipping duplicate rows
                if (!alarmSprožen and resultTable)
                {
                    tablesForOr.push_back(resultTable.value());
                    table finalTable = tablesForOr[0];

                    for (size_t i = 1; i < tablesForOr.size(); i++)
                    {
                        table &t = tablesForOr[i];

                        for (size_t b = 0; b < t.columns[0].rows.size(); b++)
                        {
                            bool exists = false;

                            for (size_t r = 0; r < finalTable.columns[0].rows.size() and !exists; r++)
                            {
                                exists = true;
                                for (size_t a = 0; a < t.columns.size(); a++)
                                    if (t.columns[a].type == "string"
                                            ? finalTable.columns[a].rows[r].contentStr != t.columns[a].rows[b].contentStr
                                            : finalTable.columns[a].rows[r].contentInt != t.columns[a].rows[b].contentInt)
                                        exists = false;
                            }

                            if (!exists)
                                for (size_t a = 0; a < t.columns.size(); a++)
                                {
                                    finalTable.columns[a].rows.push_back(t.columns[a].rows[b]);
                                }
                        }
                    }

                    printTable(finalTable);
                }
            }

            else
            {
                alarm("syntax");
            }
        }

        else if (newCommand.theCommand == "list" and newCommand.parameters.size() > 0)
        {
            if (newCommand.parameters[0] == "dbs")
            {
                for (int i = 1; i < lulek.databases.size(); i++)
                {
                    cout << lulek.databases[i].name << endl;
                }
            }

            else if (newCommand.parameters[0] == "tables")
            {
                for (int i = 1; i < lulek.databases.size(); i++)
                {
                    cout << lulek.databases[i].name << endl;
                    for (int a = 0; a < lulek.databases[i].tables.size(); a++)
                    {
                        cout << "-" << lulek.databases[i].tables[a].name;
                    }
                }
            }
        }

        else if (newCommand.theCommand == "save" or newCommand.theCommand == "bognepozabi")
        {
            savedLatest = save(&lulek);
        }

        else if (newCommand.theCommand == "load" or newCommand.theCommand == "bogspomnise")
        {
            load(&lulek);
        }

        else if ((newCommand.theCommand == "bogdaj" or newCommand.theCommand == "insert") and (newCommand.parameters[0] == "v" or newCommand.parameters[0] == "into"))
        {

            bool tableFound = false;
            int tableIndex;
            for (int i = 0; i < dbInUse.tables.size(); i++)
            {
                if (dbInUse.tables[i].name == newCommand.parameters[1])
                {
                    tableFound = true;
                    tableIndex = i;
                }
            }

            if (!tableFound)
            {
                alarm("table not found");
                alarmSprožen = true;
            }

            if (newCommand.parameters.size() != 3)
            {
                alarm("syntax");
                alarmSprožen = true;
            }

            table &tableInUse = dbInUse.tables[tableIndex];
            if (!alarmSprožen)
            {
                tableInUse = tableAfterInsertion(inputCommand, dbInUse.tables[tableIndex]);
                savedLatest = false;
                cout << "Insertion complete" << endl;
            }
        }

        else if (newCommand.theCommand == "alter" or newCommand.theCommand == "bogspremeni")
        {

            bool tableFound = false;
            table *tableInUse;
            int oldColumnsIndex;

            bool columnExists = false;

            // Iskanje tabele
            for (int i = 0; !tableFound and i < dbInUse.tables.size(); i++)
            {
                if (newCommand.parameters[0] == dbInUse.tables[i].name)
                {
                    tableFound = true;
                    tableInUse = &(dbInUse.tables[i]);
                    oldColumnsIndex = tableInUse->columns.size();
                }
            }

            if (!tableFound)
            {
                alarm("table not found");
                alarmSprožen = true;
            }

            if (newCommand.parameters[1] == "add" and !alarmSprožen)
            {

                vector<column> newColumns;
                if (newCommand.parameters.size() != 3)
                {
                    alarm("syntax");
                    alarmSprožen = true;
                }

                if (!alarmSprožen)
                {
                    newColumns = getColumns(inputCommand);
                    for (int i = 0; i < newColumns.size() and !columnExists; i++)
                    {
                        for (int a = 0; a < tableInUse->columns.size(); a++)
                        {
                            if (newColumns[i].name == tableInUse->columns[a].name)
                            {
                                columnExists = true;
                                alarm("column you tried to add already exists in table");
                                alarmSprožen = true;
                            }
                        }
                    }
                }

                if (!alarmSprožen)
                {

                    // Dodajanje columnov
                    for (int i = 0; i < newColumns.size(); i++)
                    {
                        tableInUse->columns.push_back(newColumns[i]);
                    }

                    // Dodajanje empty rowow

                    for (int i = oldColumnsIndex; i < tableInUse->columns.size(); i++)
                    {
                        for (int a = 0; a < tableInUse->columns[0].rows.size(); a++)
                        {
                            row newRow;
                            newRow.contentStr = "";
                            tableInUse->columns[i].rows.push_back(newRow);
                        }
                    }

                    savedLatest = false;

                    cout << "Altering complete" << endl;
                }
            }

            else if (newCommand.parameters[1] == "rm" and !alarmSprožen)
            {
                vector<string> columnsToRemove;
                bool columnFound = false;

                if (newCommand.parameters.size() != 3)
                {
                    alarm("syntax");
                    alarmSprožen = true;
                }

                if (!alarmSprožen)
                {
                    columnsToRemove = getColumnsAlterRm(inputCommand);
                    if (columnsToRemove.size() == 0)
                    {
                        alarmSprožen = true;
                    }
                }

                if (!alarmSprožen)
                {

                    for (int i = 0; i < columnsToRemove.size(); i++)
                    {

                        for (int a = 0; a < tableInUse->columns.size(); a++)
                        {

                            if (columnsToRemove[i] == tableInUse->columns[a].name)
                            {

                                tableInUse->columns.erase(tableInUse->columns.begin() + a);
                            }
                        }
                    }

                    savedLatest = false;

                    cout << "Altering complete";
                }
            }
        }

        else if (inputCommand == "gospod z vami")
        {
            cout << "in s tvojim duhom" << endl;
        }

        else if (inputCommand == "amen" or inputCommand == "exit")
        {
            if (!savedLatest)
            {
                cout << "would you like to save? (Y/n)" << endl
                     << ":";
                getline(cin, loadChoice);

                if (loadChoice == "" or loadChoice == "y" or loadChoice == "Y")
                {
                    savedLatest = save(&lulek);
                    cout << "okee gudbaj";
                }

                else if (loadChoice == "n" or loadChoice == "N")
                {
                    cout << "ok, gudbaj";
                }

                else
                {
                    cout << "Are u retarted? adijo.";
                }
            }
        }

        else if (newCommand.theCommand == "delete" and newCommand.parameters.size() >= 1)
        {

            if (newCommand.parameters[0] == "db")
            {
                bool dbDeleted = false;

                if (lulek.dbInUseId != 0)
                {
                    lulek.databases.erase(lulek.databases.begin() + lulek.dbInUseId);
                    dbDeleted = true;

                    cout << "Database deleted" << endl;
                }

                if (dbDeleted)
                {
                    lulek.dbInUseId = 0;
                    lulek.dbInUseName = "";
                }

                else
                {
                    alarm("you don't have any db in use");
                    alarmSprožen = true;
                }
            }

            else if (newCommand.parameters[0] == "table")
            {
                bool tableFound = false;

                if (newCommand.parameters[1][newCommand.parameters[1].length() - 1] == ',')
                {

                    // cleaning the parameters

                    for (int i = 0; i < newCommand.parameters.size(); i++)
                    {
                        if (newCommand.parameters[i][newCommand.parameters[i].length() - 1] == ',')
                        {
                            newCommand.parameters[i].pop_back();
                        }

                        cout << newCommand.parameters[i] << endl;
                    }

                    // searching for tables and removing them

                    for (int i = 1; i < newCommand.parameters.size(); i++)
                    {

                        for (int a = 0; a < dbInUse.tables.size() and !tableFound and !alarmSprožen; a++)
                        {

                            if (dbInUse.tables[a].name == newCommand.parameters[i])
                            {
                                dbInUse.tables.erase(dbInUse.tables.begin() + a);
                                tableFound = true;
                            }

                            if (!tableFound)
                            {
                                alarm("table not found");
                                alarmSprožen = true;
                            }

                            else
                            {
                                tableFound = false;
                            }
                        }
                    }
                }

                else
                {
                    bool tableFound = false;

                    for (int i = 0; i < dbInUse.tables.size() and !tableFound; i++)
                    {
                        if (dbInUse.tables[i].name == newCommand.parameters[1])
                        {
                            dbInUse.tables.erase(dbInUse.tables.begin() + i);
                            tableFound = true;
                        }
                    }

                    if (!tableFound)
                    {
                        alarm("table not found");
                        alarmSprožen = true;
                    }

                    if (!alarmSprožen)
                    {
                        cout << "Table " << newCommand.parameters[1] << " removed" << endl;
                    }
                }
            }

            if (!alarmSprožen)
            {
                savedLatest = false;
            }
        }

        else if (newCommand.theCommand == "serialconfig" and newCommand.parameters.size() == 3)
        {
            column *columnInUse;
            table *tableInUse;
            bool tableFound = false;
            bool columnFound = false;
            for (int i = 0; i < dbInUse.tables.size() and !tableFound; i++)
            {

                if (dbInUse.tables[i].name == newCommand.parameters[2])
                {
                    tableFound = true;
                    tableInUse = &dbInUse.tables[i];
                }
            }

            if (!tableFound)
            {
                alarm("table not found");
                alarmSprožen = true;
            }

            if (!alarmSprožen)
            {
                for (int i = 0; i < tableInUse->columns.size() and !columnFound; i++)
                {
                    if (tableInUse->columns[i].name == newCommand.parameters[0])
                    {
                        columnFound = true;
                        columnInUse = &tableInUse->columns[i];
                    }
                }

                if (!columnFound)
                {
                    alarm("column not found");
                    alarmSprožen = true;
                }
            }

            if (!alarmSprožen)
            {
                if (columnInUse->rows.size() == 0)
                {
                    serialConfig(tableInUse);
                    cout << "serial config successful" << endl;
                }

                else
                {
                    alarm("cannot use serialconfig if column not empty");
                    alarmSprožen = true;
                }
            }
        }

        else if (newCommand.theCommand == "")

        {
            cout << " -_-" << endl;
        }

        else if (newCommand.theCommand == "keyconfig" and newCommand.parameters[0] == "table")
        {
            bool tableFound = false;
            vector<string> columnsToFind;
            table *tableInUse;

            string referencedTableName;
            table *referencedTable;
            string referencedColumn;
            int dotIndex = 404;

            vector<int> columnIndexes;
            int refTableIndex = -1;
            int refColumnIndex = -1;

            if (newCommand.parameters[3] == "fk" and newCommand.parameters.size() != 7)
            {
                alarm("syntax");
                alarmSprožen = true;
            }

            if (!alarmSprožen and newCommand.parameters[3] == "fk" and newCommand.parameters[2] == "add")
            {
                int i = 0;
                while (dotIndex == 404 and i != newCommand.parameters[6].length())
                {
                    if (newCommand.parameters[6][i] == '.')
                    {
                        dotIndex = i;
                    }

                    else
                    {
                        referencedTableName += newCommand.parameters[6][i];
                        i++;
                    }
                }

                if (dotIndex == 404)
                {
                    alarm("syntax in reference");
                    alarmSprožen = true;

                    // dokončaj določanje referencedColumna
                }

                if (!alarmSprožen)
                {
                    i++;

                    while (i < newCommand.parameters[6].length() and !alarmSprožen)
                    {
                        if (newCommand.parameters[6][i] == '.')
                        {
                            alarm("syntax");
                            alarmSprožen = true;
                        }

                        if (!alarmSprožen)
                        {
                            referencedColumn += newCommand.parameters[6][i];
                        }
                        i++;
                    }
                }

                if (!alarmSprožen)
                {
                    refTableIndex = findTable(dbInUse, referencedTableName);
                    if (refTableIndex == -404)
                    {
                        alarmSprožen = true;
                    }
                    else
                    {
                        referencedTable = &dbInUse.tables[refTableIndex];
                    }
                }

                if (!alarmSprožen)
                {
                    refColumnIndex = findColumn(*referencedTable, referencedColumn);

                    if (refTableIndex == -404)
                    {
                        alarmSprožen = true;
                    }
                    else
                    {
                        referencedTable = &dbInUse.tables[refTableIndex];
                    }
                }
            }

            // najdi ref table in refColumn

            if (!alarmSprožen)

                if (!alarmSprožen)
                {
                    for (int i = 0; i < dbInUse.tables.size() and !tableFound; i++)
                    {
                        if (newCommand.parameters[1] == dbInUse.tables[i].name)
                        {
                            tableFound = true;
                            tableInUse = &dbInUse.tables[i];

                            cout << dbInUse.tables[i].name << endl;
                            cout << newCommand.parameters[1] << endl;
                        }
                    }

                    if (!tableFound)
                    {
                        alarmSprožen = true;
                        alarm("table not found");
                    }
                }

            if (!alarmSprožen)
            {
                for (int i = 0; i < newCommand.bracketParameters.size(); i++)
                {
                    columnsToFind.push_back(newCommand.bracketParameters[i]);
                }
            }

            if (!alarmSprožen)
            {
                if (newCommand.parameters[2] == "add" and columnsToFind.size() == 1)
                {
                    columnIndexes.push_back(findColumn(*tableInUse, columnsToFind[0]));

                    if (newCommand.parameters[3] == "pk")
                    {
                        

                        if (columnIndexes[0] != -404)
                        {
                            tableInUse->primaryKeyIndex = columnIndexes[0];
                        }

                        else
                        {
                            alarmSprožen = true;
                        }
                    }

                    else if (newCommand.parameters[3] == "fk")
                    {
                        debug("do sem prije");


                        cout<<"refColumnIndex: "<<refColumnIndex<<endl;

                        if (referencedTable->columns[refColumnIndex].type == tableInUse->columns[columnIndexes[0]].type)
                        {
                            tableInUse->foreignKeys.push_back(columnIndexes[0]);
                            tableInUse->refTablesFK.push_back(referencedTable->name);
                            referencedTable->refByTablesFk.push_back(tableInUse->name);
                        }
                    }

                    else
                    {
                        alarm("syntax");
                        alarmSprožen = true;
                    }
                }

                else if (newCommand.parameters[2] == "rm")
                {
                    if (newCommand.parameters[3] == "pk")
                    {
                    }

                    else if (newCommand.parameters[3] == "fk")
                    {
                    }

                    else
                    {
                        alarm("syntax");
                        alarmSprožen = true;
                    }
                }

                else
                {
                    alarm("syntax");
                    alarmSprožen = true;
                }
            }
        }
        else
        {
            alarm("sytnax");
        }

        alarmSprožen = false;
    }
}

int findColumn(table tableForSearching, string columnForSearching)
{
    bool columnFound = false;
    int returnValue = -404;

    for (int i = 0; i < tableForSearching.columns.size() and !columnFound; i++)
    {
        if (tableForSearching.columns[i].name == columnForSearching)
        {
            columnFound = true;
            returnValue = i;
        }
    }

    if (!columnFound)
    {
        alarm("column not found");
    }

    return returnValue;
}

int findTable(database dbForSearching, string tableForSearching)
{
    bool tableFound = false;
    int returnValue = -404;

    for (int i = 0; i < dbForSearching.tables.size() and !tableFound; i++)
    {
        if (dbForSearching.tables[i].name == tableForSearching)
        {
            tableFound = true;
            returnValue = i;
        }
    }

    if (!tableFound)
    {
        alarm("table not found");
    }

    return returnValue;
}

void serialConfig(table *newTable)
{
    bool alarmSprožen = false;

    int serialStart;
    int serialIncrease;

    cout << "Serial start at: ";
    cin >> serialStart;

    if (serialStart < 0 or serialStart > 10000000)
    {
        alarm("invalid input, serial start range is 0-10000000");
        alarmSprožen = true;
    }

    if (!alarmSprožen)
    {
        cout << "Serial increase by: ";
        cin >> serialIncrease;

        if (serialIncrease > 10000000)
        {
            alarm("invalid input, serial increase range is 0-10000000");
            alarmSprožen = true;
        }
    }

    if (!alarmSprožen)
    {
        newTable->columns[0].serialStart = serialStart;
        newTable->columns[0].serialIncrease = serialIncrease;
    }
}
// error notification
void alarm(string type)
{
    cout << "error: " << type << endl;
}

void debug(string message)
{
    cout << message << endl;
}

bool save(subp *lulek)
{
    ofstream file("db.txt", ios::out | ios::trunc);

    // Check whether the file opened
    if (!file.is_open())
    {
        cerr << "Unable to open file";
    }

    // Write data

    for (int i = 1; i < lulek->databases.size(); i++)
    {
        database &thisDB = lulek->databases[i];
        file << "*" << thisDB.name << endl;

        for (int a = 0; a < thisDB.tables.size(); a++)
        {
            table &thisTable = thisDB.tables[a];
            file << "-" << thisTable.name << endl;

            for (int b = 0; b < thisTable.columns.size(); b++)
            {
                column &thisColumn = thisTable.columns[b];
                file << "." << thisColumn.name << ";" << thisColumn.type;
                if (b == thisTable.primaryKeyIndex)
                {
                    cout << "+" << endl;
                }

                else if (thisTable.foreignKeys.size() < 0)
                {
                    for (int fki = 0; fki < thisTable.foreignKeys.size(); fki++)
                    {
                        if (b == thisTable.foreignKeys[fki])
                        {
                            cout << "-" << endl;
                        }
                    }
                }

                else
                {
                    cout << endl;
                }

                for (int c = 0; c < thisColumn.rows.size(); c++)
                {
                    row thisRow = thisColumn.rows[c];
                    file << "," << thisRow.contentStr << endl;
                }
            }
        }
    }

    // Close the file
    file.close();

    cout << "saved" << endl;
    return true;
}
table printIf(table *tableInUse, string tableMentioned, string conditionType, column *columnInUse, string conditionStr, int columnIndex, string operatorStr)
{

    vector<column> newColumns;
    int conditionInt;
    for (int a = 0; a < tableInUse->columns.size(); a++)
    {
        column newColumn(tableInUse->columns[a].name, tableInUse->columns[a].type);
        newColumns.push_back(newColumn);
    }

    table newTable(tableMentioned, newColumns);

    if (conditionType == "intType")
    {
        conditionInt = stoi(conditionStr);

        if (operatorStr == "=")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentInt == conditionInt)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                }
            }
        }

        else if (operatorStr == "<")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentInt < conditionInt)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                }
            }
        }

        else if (operatorStr == ">")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentInt > conditionInt)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                }
            }
        }

        else if (operatorStr == "<=")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentInt <= conditionInt)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                }
            }
        }

        else if (operatorStr == ">=")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentInt >= conditionInt)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                }
            }
        }

        else if (operatorStr == "!=")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentInt != conditionInt)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                }
            }
        }

        else
        {
            cout << "Operator unknown" << endl;
        }
    }

    else if (conditionType == "strType")
    {
        if (operatorStr == "=")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentStr == conditionStr)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                    debug("ts shit happened");
                }
            }
        }

        if (operatorStr == "!=")
        {
            for (int i = 0; i < columnInUse->rows.size(); i++)
            {
                if (columnInUse->rows[i].contentStr != conditionStr)
                {
                    ifStatementMakeTable(tableInUse, newTable, i);
                }
            }
        }
    }
    return newTable;
}

void ifStatementMakeTable(table *tableInUse, table &newTable, int i)
{
    for (int a = 0; a < tableInUse->columns.size(); a++)
    {
        newTable.columns[a].rows.push_back(tableInUse->columns[a].rows[i]); // copies int and string
    }
}
void load(subp *lulek)
{
    ifstream file("db.txt");

    if (!file.is_open())
    {
        cerr << "Unable to open file" << endl;
    }

    if (lulek->databases.size() > 1)
    {
        lulek->databases.erase(lulek->databases.begin() + 1, lulek->databases.end());
    }

    string line;
    string tempName;
    string columnType;

    int valueInt;
    int index = 0;
    bool isInt = false;
    bool isString = false;

    vector<column> allColumns;

    database *currentDB = nullptr;
    table *currentTable = nullptr;
    column *currentColumn = nullptr;

    while (getline(file, line))
    {

        if (line[0] == '.')
        {
            for (int i = 1; line[i] != ';'; i++)
            {
                tempName += line[i];

                index = i;
            }

            for (int i = index + 2; i < line.length(); i++)
            {
                columnType += line[i];
            }
        }

        else if (line[0] == ',')
        {
            for (int i = 1; i < line.length(); i++)
            {
                if (!isString and (line[i] >= '0' and line[i] <= '9'))
                {
                    isInt = true;
                }

                else
                {
                    isString = true;
                }

                tempName += line[i];
            }
        }

        else
        {

            for (int i = 1; i < line.length(); i++)
            {
                tempName += line[i];
            }
        }

        //* označuje bazo
        if (line[0] == '*')
        {
            database newDB(tempName, lulek->databases.size());
            lulek->databases.push_back(newDB);
            currentDB = &lulek->databases.back();
            cout << "loaded db " << newDB.name << endl;
        }

        //- označuje table
        if (line[0] == '-')
        {
            table newTable(tempName, allColumns);
            currentDB->tables.push_back(newTable);
            currentTable = &currentDB->tables.back();
        }
        //. označuje columne
        if (line[0] == '.')
        {
            column newColumn(tempName, columnType);
            currentTable->columns.push_back(newColumn);
            currentColumn = &currentTable->columns.back();
        }
        //, označuje rowe

        if (line[0] == ',')
        {
            row newRow;
            newRow.contentStr = tempName;

            if (isInt and !isString)
            {
                newRow.contentInt = stoi(tempName);
            }

            else
            {
                newRow.contentInt = -1;
            }

            currentColumn->rows.push_back(newRow);

            isInt = false;
            isString = false;
        }

        tempName = "";
        columnType = "";
    }
}

// Funkcija ki preko parametrov ustvari novo tabelo (po insertanju)

table tableAfterInsertion(string inputCommand, table &tableInuse)
{

    vector<row> rows;
    string latestInsert = "";
    string rowContentStr;
    bool isInt = false;
    bool isSerial = false;
    bool isString = false;

    vector<string> rowsStr;

    int i = 0;

    while (inputCommand[i] != '(')
    {
        i++;
    }
    i++;
    int counter = 0;
    while (inputCommand[i] != '\0')
    {

        if (inputCommand[i] == ',' or inputCommand[i] == ')')
        {

            if (tableInuse.columns[counter].type == "serial")
            {
                rowsStr.push_back("xSerx");
            }

            rowsStr.push_back(rowContentStr);

            counter++;
            rowContentStr = "";

            if (inputCommand[i] == ',')
                i += 2;
            else
            {
                i++;
            }
        }

        else
        {

            rowContentStr += inputCommand[i];
            i++;
        }
    }

    for (int i = 0; i < rowsStr.size(); i++)
    {

        for (int a = 0; a < rowsStr[i].length(); a++)
        {
            if (!isString and (rowsStr[i][a] > '0' and rowsStr[i][a] < '9'))
            {

                isInt = true;
            }

            else
            {
                isString = true;
            }
        }

        if (isInt)
        {
            row newRow;
            newRow.contentInt = stoi(rowsStr[i]);
            newRow.contentStr = rowsStr[i];
            tableInuse.columns[i].rows.push_back(newRow);
            isInt = false;
        }

        else
        {
            if (rowsStr[i] == "xSerx")
            {
                row newRow;

                if (tableInuse.columns[i].rows.size() == 0)
                {
                    newRow.contentInt = tableInuse.columns[i].serialStart;
                    newRow.contentStr = to_string(newRow.contentInt);
                }

                else
                {
                    newRow.contentInt = tableInuse.columns[i].rows[tableInuse.columns[i].rows.size() - 1].contentInt + tableInuse.columns[i].serialIncrease;
                    newRow.contentStr = to_string(newRow.contentInt);
                }

                tableInuse.columns[i].rows.push_back(newRow);
            }

            else
            {
                row newRow;
                newRow.contentStr = rowsStr[i];
                tableInuse.columns[i].rows.push_back(newRow);
            }
        }
    }

    return tableInuse;
}

vector<string> getColumnsAlterRm(string inputCommand)
{
    vector<string> columnsToRm;
    vector<string> emptyVector;
    string columnToAdd = "";
    bool alarmSprozen = false;

    int index = 0;

    if (!alarmSprozen)
    {

        while (inputCommand[index] != '(')
        {
            index++;
        }

        index++;

        while (inputCommand[index] != '\0' and !alarmSprozen)
        {

            while (inputCommand[index] != ',' and !alarmSprozen and inputCommand[index] != ')')
            {

                if (inputCommand[index] == ' ' and inputCommand[index - 1] != ',')
                {
                    alarmSprozen = true;
                    alarm("syntax error");
                }

                else if (!alarmSprozen and inputCommand[index] != ' ')
                {
                    columnToAdd += inputCommand[index];
                }

                index++;
            }

            columnsToRm.push_back(columnToAdd);
            columnToAdd = "";
            index++;
        }
    }

    if (!alarmSprozen)
    {
        return columnsToRm;
    }

    else
    {
        return emptyVector;
    }
}
vector<column> getColumns(string inputCommand)
{

    vector<column> columns;
    string tableColumn;

    vector<string> columnsString;
    string columnString;

    int i = 0;

    while (inputCommand[i] != '(')
    {
        i++;
    }
    i++;

    while (inputCommand[i] != '\0')
    {
        if (inputCommand[i] == ',' or inputCommand[i] == ')')
        {
            columnsString.push_back(columnString);

            columnString = "";
            if (inputCommand[i] == ',')
                i += 2;
            else
            {
                i++;
            }
        }

        else
        {
            columnString += inputCommand[i];
            i++;
        }
    }

    string type = "";
    string name = "";

    for (int i = 0; i < columnsString.size(); i++)
    {

        for (int a = 0; a < columnsString[i].length(); a++)
        {

            while (columnsString[i][a] != ' ')
            {
                type += columnsString[i][a];
                a++;
            }

            a++;
            while (columnsString[i][a] != ',' and columnsString[i][a] != '\0')
            {
                name += columnsString[i][a];
                a++;
            }

            column newColumn(name, type);
            columns.push_back(newColumn);
            name = "";
            type = "";
        }
    }

    return columns;
}

void printTable(table &tableInUse)
{
    cout << "-" << tableInUse.name << "-" << endl;

    int sizeOfColumns = tableInUse.columns.size();

    if (sizeOfColumns == 0)
    {
        cout << "(prazna tabela)" << endl
             << endl;
        return;
    }

    vector<int> longestRowSize;
    vector<int> numberOfDashes;
    vector<int> spacesLeft;
    vector<int> spacesRight;
    int totalRowLength = 1;
    int numberOfRows = 0;

    // Za vsak column ki je v tabeli
    for (int a = 0; a < sizeOfColumns; a++)
    {
        column &columnInUse = tableInUse.columns[a];
        int nameLength = columnInUse.name.length();
        int sizeOfRows = columnInUse.rows.size();

        longestRowSize.push_back(nameLength);

        // iscemo najdaljsi row v tem columnu
        for (int b = 0; b < sizeOfRows; b++)
        {
            int rowLength = columnInUse.rows[b].contentStr.length();

            if (rowLength > longestRowSize[a])
            {
                longestRowSize[a] = rowLength;
            }
        }

        if (sizeOfRows > numberOfRows)
        {
            numberOfRows = sizeOfRows;
        }

        numberOfDashes.push_back(longestRowSize[a] + 4);
        totalRowLength += numberOfDashes[a] + 1;

        // Za računanje klko spacov rabimo da damo ime na sredino
        int spaces = numberOfDashes[a] - nameLength;
        spacesLeft.push_back(spaces / 2);
        spacesRight.push_back(spaces - spaces / 2);
    }

    // Izpisovanje zgornjega okvirja
    for (int a = 0; a < totalRowLength; a++)
    {
        cout << "-";
    }

    cout << endl
         << "|";

    // Izpisovanje imen columnov
    for (int a = 0; a < sizeOfColumns; a++)
    {
        for (int c = 0; c < spacesLeft[a]; c++)
        {
            cout << " ";
        }

        cout << tableInUse.columns[a].name;

        for (int c = 0; c < spacesRight[a]; c++)
        {
            cout << " ";
        }

        cout << "|";
    }

    cout << endl
         << "-";

    // Izpisovanje crte pod imeni
    for (int a = 0; a < sizeOfColumns; a++)
    {
        for (int c = 0; c < numberOfDashes[a]; c++)
        {
            cout << "-";
        }

        if (a == sizeOfColumns - 1)
        {
            cout << "|";
        }
        else
        {
            cout << "+";
        }
    }

    cout << endl;

    // Izpisovanje vseh rowow (vsak drugi je prazen, zadnjega praznega ni)
    for (int a = 0; a < numberOfRows * 2 - 1; a++)
    {
        int indexRowa = a / 2;

        cout << "|";

        for (int b = 0; b < sizeOfColumns; b++)
        {
            column &columnInUse = tableInUse.columns[b];
            int sizeOfRows = columnInUse.rows.size();

            if (a % 2 == 0 && indexRowa < sizeOfRows)
            {
                row &currentRow = columnInUse.rows[indexRowa];
                int contentLength = currentRow.contentStr.length();

                cout << currentRow.contentStr;

                for (int c = 0; c < numberOfDashes[b] - contentLength; c++)
                {
                    cout << " ";
                }
            }
            else
            {
                for (int c = 0; c < numberOfDashes[b]; c++)
                {
                    cout << " ";
                }
            }

            cout << "|";
        }

        cout << endl;
    }

    // Izpisovanje spodnjega okvirja
    for (int a = 0; a < totalRowLength; a++)
    {
        cout << "-";
    }

    cout << endl
         << endl;
}
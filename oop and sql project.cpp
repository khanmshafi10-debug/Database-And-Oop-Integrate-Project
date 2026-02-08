#include <iostream>
#include <windows.h>
#include <iomanip>
#include <ctime>
#include <fstream>
#include <sstream>
#include <cctype>
#include <limits>
#include <conio.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <sql.h>
#include <vector>
#include<map>
#define _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS

using namespace std;

// ========== Custom Array Implementation ==========
template <typename T>
class SimpleArray {
private:
    T* data;
    int capacity;
    int size;

public:
    // Constructor - allocates raw memory without constructing objects
    SimpleArray(int initialCapacity = 10) : capacity(initialCapacity), size(0) {
        data = static_cast<T*>(operator new[](capacity * sizeof(T)));
    }

    // Destructor - destroys all objects and frees memory
    ~SimpleArray() {
        clear();
        operator delete[](data);
    }

    // Copy constructor
    SimpleArray(const SimpleArray& other) : capacity(other.capacity), size(other.size) {
        data = static_cast<T*>(operator new[](capacity * sizeof(T)));
        for (int i = 0; i < size; i++) {
            new (&data[i]) T(other.data[i]);
        }
    }

    // Move constructor
    SimpleArray(SimpleArray&& other) noexcept
        : data(other.data), capacity(other.capacity), size(other.size) {
        other.data = nullptr;
        other.capacity = 0;
        other.size = 0;
    }

    // Move assignment operator
    SimpleArray& operator=(SimpleArray&& other) noexcept {
        if (this != &other) {
            clear();
            operator delete[](data);

            data = other.data;
            capacity = other.capacity;
            size = other.size;

            other.data = nullptr;
            other.capacity = 0;
            other.size = 0;
        }
        return *this;
    }

    void swap(SimpleArray& other) noexcept {
        std::swap(data, other.data);
        std::swap(capacity, other.capacity);
        std::swap(size, other.size);
    }

    void push_back(const T& value) {
        if (size >= capacity) {
            resize(capacity * 2);
        }
        new (&data[size++]) T(value);
    }

    void push_back(T&& value) {
        if (size >= capacity) {
            resize(capacity * 2);
        }
        new (&data[size++]) T(std::move(value));
    }

    T& operator[](int index) {
        return data[index];
    }

    const T& operator[](int index) const {
        return data[index];
    }

    int getSize() const {
        return size;
    }

    bool isEmpty() const {
        return size == 0;
    }

    void clear() {
        for (int i = 0; i < size; i++) {
            data[i].~T();
        }
        size = 0;
    }

private:
    void resize(int newCapacity) {
        T* newData = static_cast<T*>(operator new[](newCapacity * sizeof(T)));

        for (int i = 0; i < size; i++) {
            new (&newData[i]) T(std::move(data[i]));
            data[i].~T();
        }

        operator delete[](data);
        data = newData;
        capacity = newCapacity;
    }
};

// ========== Custom Pair Implementation ==========
template <typename K, typename V>
class SimplePair {
public:
    K first;
    V second;

    SimplePair(const K& k, const V& v) : first(k), second(v) {}
};

// ========== Custom Map Implementation ==========
template <typename K, typename V>
class SimpleMap {
private:
    SimpleArray<SimplePair<K, V>> pairs;

public:
    void insert(const K& key, const V& value) {
        for (int i = 0; i < pairs.getSize(); i++) {
            if (pairs[i].first == key) {
                pairs[i].second = value;
                return;
            }
        }
        pairs.push_back(SimplePair<K, V>(key, value));
    }

    V& operator[](const K& key) {
        for (int i = 0; i < pairs.getSize(); i++) {
            if (pairs[i].first == key) {
                return pairs[i].second;
            }
        }
        pairs.push_back(SimplePair<K, V>(key, V()));
        return pairs[pairs.getSize() - 1].second;
    }

    int count(const K& key) const {
        for (int i = 0; i < pairs.getSize(); i++) {
            if (pairs[i].first == key) {
                return 1;
            }
        }
        return 0;
    }

    int size() const {
        return pairs.getSize();
    }

    void clear() {
        pairs.clear();
    }

    bool contains(const K& key) const {
        return count(key) > 0;
    }
};

// ========== Console Utilities ==========
class Console {
public:
    enum Color {
        BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, YELLOW, WHITE,
        GRAY, LIGHT_BLUE, LIGHT_GREEN, LIGHT_CYAN,
        LIGHT_RED, LIGHT_MAGENTA, LIGHT_YELLOW, BRIGHT_WHITE
    };

    static void setColor(Color fg, Color bg = BLACK) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(hConsole, fg | (bg << 4));
    }
    static void reset() { setColor(WHITE, BLACK); }
    static void clear() { system("cls"); }
    static void sleep(int ms) { Sleep(ms); }
    static void drawHeader(const string& title) {
        setColor(LIGHT_CYAN);
        cout << "\n" << string(50, '=') << "\n  " << title << "\n" << string(50, '=') << "\n";
        reset();
    }
    static void drawSubHeader(const string& title) {
        setColor(LIGHT_BLUE);
        cout << "\n" << string(40, '-') << "\n  " << title << "\n" << string(40, '-') << "\n";
        reset();
    }
    static void drawProgressBar(int percent) {
        setColor(LIGHT_GREEN);
        cout << "[";
        for (int i = 0; i < 20; i++) cout << (i < percent / 5 ? "=" : " ");
        cout << "] " << percent << "%\r";
        cout.flush();
        reset();
    }
    static void drawMenuBox(const SimpleArray<string>& options) {
        setColor(LIGHT_MAGENTA);
        cout << "\n" << string(30, '=') << "\n";
        for (int i = 0; i < options.getSize(); i++) {
            cout << " " << i + 1 << ". " << options[i] << "\n";
        }
        cout << string(30, '=') << "\n";
        reset();
    }

    static void showError(const string& message) {
        setColor(LIGHT_RED);
        cout << "[!] " << message << endl;
        reset();
    }

    static void showSuccess(const string& message) {
        setColor(LIGHT_GREEN);
        cout << "[+] " << message << endl;
        reset();
    }

    static void showWarning(const string& message) {
        setColor(YELLOW);
        cout << "[!] " << message << endl;
        reset();
    }

    static void showInfo(const string& message) {
        setColor(LIGHT_BLUE);
        cout << "[i] " << message << endl;
        reset();
    }

    static void drawNetworkTopology(const SimpleArray<string>& devices) {
        setColor(LIGHT_CYAN);
        cout << "NETWORK TOPOLOGY:\n";
        cout << "+---------------------------------------+\n";
        cout << "|                                       |\n";

        for (int i = 0; i < devices.getSize(); i++) {
            cout << "|  o " << left << setw(35) << devices[i] << " |\n";
            if (i < devices.getSize() - 1) {
                cout << "|  |" << string(36, ' ') << "|\n";
                cout << "|  |" << string(36, ' ') << "|\n";
                cout << "|  v" << string(36, ' ') << "|\n";
            }
        }

        cout << "|                                       |\n";
        cout << "+---------------------------------------+\n";
        reset();
    }
};

// ========== Logger System ==========
class Logger {
    static const string LOG_FILE;

public:
    static void log(const string& message) {
        ofstream logFile(LOG_FILE, ios::app);
        if (!logFile.is_open()) {
            // If we can't open the file, output to console as fallback
            Console::showError("Failed to open log file: " + LOG_FILE);
            return;
        }

        try {
            time_t now = time(nullptr);
            struct tm timeinfo;
            localtime_s(&timeinfo, &now);
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", &timeinfo);

            logFile << "[" << timeStr << "] " << message << endl;
        }
        catch (const exception& e) {
            Console::showError("Logging failed: " + string(e.what()));
        }

        // No need to explicitly close, destructor will handle it
    }

    static void clearLog() {
        ofstream logFile(LOG_FILE);
        if (logFile.is_open()) {
            logFile << "=== NETWORK SIMULATOR LOG ===\n";
            logFile.close();
        }
    }

    static void viewLog() {
        ifstream logFile(LOG_FILE);
        if (logFile.is_open()) {
            Console::drawHeader("SYSTEM LOG");
            string line;
            while (getline(logFile, line)) {
                if (line.find("ERROR") != string::npos) {
                    Console::setColor(Console::LIGHT_RED);
                }
                else if (line.find("WARNING") != string::npos) {
                    Console::setColor(Console::YELLOW);
                }
                else if (line.find("INFO") != string::npos) {
                    Console::setColor(Console::LIGHT_BLUE);
                }
                else {
                    Console::setColor(Console::WHITE);
                }
                cout << line << endl;
            }
            Console::reset();
            logFile.close();
        }
        else {
            Console::showError("Unable to open log file");
        }
    }
};
const string Logger::LOG_FILE = "network_simulator.log";
// ========== Database Classes ==========
class DatabaseConnector {
private:
    SQLHENV hEnv;
    SQLHDBC hDbc;
    SQLHSTMT hStmt;
    bool connected;

    void showSQLError(SQLSMALLINT handleType, SQLHANDLE handle) {
        SQLCHAR sqlState[6] = { 0 };
        SQLCHAR message[SQL_MAX_MESSAGE_LENGTH] = { 0 };
        SQLINTEGER nativeError = 0;
        SQLSMALLINT msgLen = 0;
        SQLSMALLINT recNum = 1;

        while (SQLGetDiagRecA(handleType, handle, recNum++, sqlState, &nativeError,
            message, SQL_MAX_MESSAGE_LENGTH, &msgLen) == SQL_SUCCESS) {
            Console::showError(string("SQL Error [") + (char*)sqlState + "] (" +
                to_string(nativeError) + "): " + (char*)message);
        }
    }

public:
    DatabaseConnector() : hEnv(NULL), hDbc(NULL), hStmt(NULL), connected(false) {}

    ~DatabaseConnector() { disconnect(); }

    bool connect(const string& server, const string& database) {
        // Environment setup
        if (SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv) != SQL_SUCCESS) {
            Console::showError("Error allocating environment handle");
            return false;
        }

        if (SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0) != SQL_SUCCESS) {
            showSQLError(SQL_HANDLE_ENV, hEnv);
            SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
            return false;
        }

        // Connection setup
        if (SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc) != SQL_SUCCESS) {
            Console::showError("Error allocating connection handle");
            SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
            return false;
        }

        string connStr = "DRIVER={ODBC Driver 17 for SQL Server};SERVER=" + server +
            ";DATABASE=" + database + ";Trusted_Connection=yes;";

        SQLCHAR outConnStr[1024];
        SQLSMALLINT outConnStrLen;

        SQLRETURN ret = SQLDriverConnectA(hDbc, NULL, (SQLCHAR*)connStr.c_str(), SQL_NTS,
            outConnStr, sizeof(outConnStr), &outConnStrLen,
            SQL_DRIVER_NOPROMPT);

        if (!SQL_SUCCEEDED(ret)) {
            showSQLError(SQL_HANDLE_DBC, hDbc);
            disconnect();
            return false;
        }

        // Statement handle
        if (SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt) != SQL_SUCCESS) {
            Console::showError("Error allocating statement handle");
            disconnect();
            return false;
        }

        connected = true;
        return true;
    }

    bool executeQuery(const string& query) {
        if (!connected) {
            Console::showError("Not connected to database");
            return false;
        }

        // Reset previous statement
        SQLFreeStmt(hStmt, SQL_CLOSE);
        SQLFreeStmt(hStmt, SQL_UNBIND);
        SQLFreeStmt(hStmt, SQL_RESET_PARAMS);

        SQLRETURN ret = SQLExecDirectA(hStmt, (SQLCHAR*)query.c_str(), SQL_NTS);
        if (!SQL_SUCCEEDED(ret)) {
            showSQLError(SQL_HANDLE_STMT, hStmt);
            return false;
        }

        return true;
    }

    vector<map<string, string>> fetchResults() {
        vector<map<string, string>> results;
        SQLSMALLINT numCols = 0;

        // Check for results
        if (SQLNumResultCols(hStmt, &numCols) != SQL_SUCCESS || numCols == 0) {
            return results;
        }

        // Get column metadata
        vector<SQLSMALLINT> colTypes(numCols);
        vector<string> colNames;
        for (SQLSMALLINT i = 0; i < numCols; i++) {
            SQLCHAR colName[256];
            SQLSMALLINT nameLen, dataType;
            SQLULEN colSize;
            SQLSMALLINT decimals, nullable;

            if (SQLDescribeColA(hStmt, i + 1, colName, sizeof(colName), &nameLen,
                &dataType, &colSize, &decimals, &nullable) == SQL_SUCCESS) {
                colNames.emplace_back((char*)colName);
                colTypes[i] = dataType;
            }
        }

        // Fetch data
        while (true) {
            SQLRETURN ret = SQLFetch(hStmt);
            if (ret == SQL_NO_DATA) break;
            if (!SQL_SUCCEEDED(ret)) {
                showSQLError(SQL_HANDLE_STMT, hStmt);
                break;
            }

            map<string, string> row;
            for (SQLSMALLINT i = 0; i < numCols; i++) {
                SQLLEN indicator;
                SQLCHAR buffer[65536]; // 64KB buffer

                SQLRETURN dataRet = SQLGetData(hStmt, i + 1, SQL_C_CHAR,
                    buffer, sizeof(buffer), &indicator);

                if (!SQL_SUCCEEDED(dataRet)) {
                    row[colNames[i]] = "[DATA ERROR]";
                    showSQLError(SQL_HANDLE_STMT, hStmt);
                }
                else if (indicator == SQL_NULL_DATA) {
                    row[colNames[i]] = "NULL";
                }
                else {
                    row[colNames[i]] = string((char*)buffer);
                }
            }
            results.push_back(row);
        }

        return results;
    }

    SQLLEN getAffectedRows() {
        SQLLEN rowCount = 0;
        SQLRowCount(hStmt, &rowCount);
        return rowCount;
    }

    void disconnect() {
        if (hStmt) SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
        if (hDbc) {
            SQLDisconnect(hDbc);
            SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        }
        if (hEnv) SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        connected = false;
    }
};

class QueryExecutor {
private:
    DatabaseConnector db;

    string trimQuery(const string& query) {
        size_t start = query.find_first_not_of(" \t\n\r");
        size_t end = query.find_last_not_of(" \t\n\r");
        return (start == string::npos) ? "" : query.substr(start, end - start + 1);
    }

    void displayResults(const vector<map<string, string>>& results) {
        if (results.empty()) {
            Console::showInfo("No data found");
            return;
        }

        // Calculate column widths
        map<string, size_t> colWidths;
        for (const auto& col : results[0]) {
            colWidths[col.first] = col.first.length();
        }

        for (const auto& row : results) {
            for (const auto& col : row) {
                colWidths[col.first] = max(colWidths[col.first], col.second.length());
            }
        }

        // Print header
        Console::setColor(Console::LIGHT_CYAN);
        cout << "+";
        for (const auto& col : colWidths) {
            cout << string(col.second + 2, '-') << "+";
        }
        cout << "\n|";

        for (const auto& col : colWidths) {
            cout << " " << left << setw(col.second) << col.first << " |";
        }
        cout << "\n+";

        for (const auto& col : colWidths) {
            cout << string(col.second + 2, '-') << "+";
        }
        cout << endl;

        // Print rows
        Console::setColor(Console::WHITE);
        for (const auto& row : results) {
            cout << "|";
            for (const auto& col : colWidths) {
                cout << " " << left << setw(col.second) << row.at(col.first) << " |";
            }
            cout << endl;
        }

        // Print footer
        Console::setColor(Console::LIGHT_CYAN);
        cout << "+";
        for (const auto& col : colWidths) {
            cout << string(col.second + 2, '-') << "+";
        }
        Console::reset();
        cout << "\n" << results.size() << " row(s) returned\n";
    }

public:
    void run() {
        Console::clear();
        Console::drawHeader("DATABASE QUERY EXECUTOR");

        // Connection setup
        string server, database;
        cout << "Enter server name: ";
        getline(cin, server);
        cout << "Enter database name: ";
        getline(cin, database);

        Console::showInfo("Connecting to database...");
        if (!db.connect(server, database)) {
            Console::showError("Connection failed!");
            return;
        }

        Console::showSuccess("Connected to database successfully!");

        // Main loop
        while (true) {
            Console::drawSubHeader("QUERY EXECUTION");
            cout << "Enter SQL query (type 'exit' to quit):\n> ";

            string query;
            getline(cin, query);
            query = trimQuery(query);

            if (query.empty()) continue;
            if (query == "exit") break;

            // Execute query
            if (db.executeQuery(query)) {
                vector<map<string, string>> results = db.fetchResults();
                if (!results.empty()) {
                    displayResults(results);
                }
                else {
                    SQLLEN affected = db.getAffectedRows();
                    if (affected >= 0) {
                        Console::showInfo(to_string(affected) + " row(s) affected");
                    }
                    else {
                        Console::showSuccess("Query executed successfully");
                    }
                }
            }

            cout << "\nPress Enter to continue...";
            cin.ignore();
        }

        db.disconnect();
        Console::showSuccess("Disconnected from database");
    }
};
// Forward declarations
class NetworkDevice;
class Router;
class Switch;
class Firewall;
class NetworkSimulator;

// ========== Help System ==========
class HelpSystem {
public:
    static void showGeneralHelp() {
        Console::drawHeader("HELP SYSTEM");
        Console::setColor(Console::LIGHT_CYAN);
        cout << "This Enterprise Network Simulator allows you to:\n";
        cout << "1. Create and manage network devices (Routers, Switches, Firewalls)\n";
        cout << "2. Simulate network traffic and operations\n";
        cout << "3. Run diagnostics and view device status\n";
        cout << "4. Save and load network configurations\n";
        cout << "5. View network topology and statistics\n\n";
        cout << "6. Database Project (Run SQL queries)\n"; 
        cout << "7. Exit\n\n";

        Console::setColor(Console::YELLOW);
        cout << "Navigation:\n";
        cout << "- Use numbers to select menu options\n";
        cout << "- Press Enter to continue after each operation\n";
        cout << "- Admin functions require password (default: 'admin123')\n";
        Console::reset();
    }

    static void showDeviceHelp(const string& deviceType) {
        Console::drawHeader(deviceType + " HELP");
        if (deviceType == "Router") {
            Console::setColor(Console::LIGHT_BLUE);
            cout << "Routers are networking devices that forward data packets between networks.\n";
            cout << "Key Features:\n";
            cout << "- Routing tables\n";
            cout << "- Packet forwarding\n";
            cout << "- Basic firewall capabilities\n";
            cout << "- Network address translation (NAT)\n";
        }
        else if (deviceType == "Switch") {
            Console::setColor(Console::LIGHT_MAGENTA);
            cout << "Switches are networking devices that connect devices on a network.\n";
            cout << "Key Features:\n";
            cout << "- Multiple ports for device connections\n";
            cout << "- MAC address learning\n";
            cout << "- VLAN support\n";
            cout << "- Spanning Tree Protocol (STP)\n";
        }
        else if (deviceType == "Firewall") {
            Console::setColor(Console::LIGHT_RED);
            cout << "Firewalls are security devices that monitor and control network traffic.\n";
            cout << "Key Features:\n";
            cout << "- Access control lists (ACLs)\n";
            cout << "- Intrusion detection/prevention\n";
            cout << "- VPN support\n";
            cout << "- Threat monitoring\n";
        }
        Console::reset();
    }

    static void showAdminHelp() {
        Console::drawHeader("ADMIN HELP");
        Console::setColor(Console::LIGHT_GREEN);
        cout << "Admin functions allow you to:\n";
        cout << "- View system logs\n";
        cout << "- Clear logs\n";
        cout << "- Backup/restore configurations\n";
        cout << "- Reset the simulator\n";
        cout << "- Change admin password\n\n";
        cout << "Default admin password: admin123\n";
        Console::reset();
    }
};

// ========== Base Network D evice (updated) ==========
class NetworkDevice {
protected:
    string id;
    string name;
    string manufacturer;
    string model;
    bool isPoweredOn;
    time_t powerOnTime;
    static int totalDevices;
    static int activeDevices;

    string generateID() {
        const string chars = "ABCDEF0123456789";
        string id = "DEV-";
        for (int i = 0; i < 6; i++) id += chars[rand() % chars.length()];
        return id;
    }

public:
    NetworkDevice(string name, string mfr, string mdl)
        : name(name), manufacturer(mfr), model(mdl), isPoweredOn(false) {
        id = generateID();
        totalDevices++;
        Logger::log("INFO: Created device " + id + " (" + name + ")");
    }

    virtual ~NetworkDevice() {
        if (isPoweredOn) activeDevices--;
        totalDevices--;
        Logger::log("INFO: Destroyed device " + id + " (" + name + ")");
    }

    virtual void powerOn() {
        if (!isPoweredOn) {
            isPoweredOn = true;
            powerOnTime = time(nullptr);
            activeDevices++;
            Console::setColor(Console::LIGHT_GREEN);
            cout << "[+] " << name << " (" << id << ") powered ON\n";
            Console::reset();
            Logger::log("INFO: Device " + id + " powered ON");
        }
    }

    virtual void powerOff() {
        if (isPoweredOn) {
            isPoweredOn = false;
            activeDevices--;
            Console::setColor(Console::LIGHT_RED);
            cout << "[-] " << name << " (" << id << ") powered OFF\n";
            Console::reset();
            Logger::log("INFO: Device " + id + " powered OFF");
        }
    }

    virtual void displayInfo() const = 0;
    virtual void runDiagnostics() = 0;
    virtual string getType() const = 0;

    virtual void runDiagnostics(bool detailed) {
        if (detailed) {
            Console::setColor(Console::YELLOW);
            cout << "\nRunning detailed diagnostics on " << name << "...\n";
            Console::sleep(1000);
            cout << "1. Advanced hardware check: OK\n";
            Console::sleep(500);
            cout << "2. Performance metrics: NORMAL\n";
            Console::sleep(300);
            cout << "3. Security audit: PASSED\n";
            Console::setColor(Console::LIGHT_GREEN);
            cout << "All detailed diagnostics passed!\n";
            Console::reset();
            Logger::log("INFO: Detailed diagnostics passed for " + id);
        }
        else {
            runDiagnostics();
        }
    }

    string getUptime() const {
        if (!isPoweredOn) return "00:00:00";
        time_t now = time(nullptr);
        int secs = static_cast<int>(difftime(now, powerOnTime));
        int hours = secs / 3600;
        int mins = (secs % 3600) / 60;
        int remainingSecs = secs % 60;
        char buffer[9];
        sprintf_s(buffer, sizeof(buffer), "%02d:%02d:%02d", hours, mins, remainingSecs);
        return string(buffer);
    }

    static int getTotalDevices() { return totalDevices; }
    static int getActiveDevices() { return activeDevices; }
    string getID() const { return id; }
    string getName() const { return name; }
    string getManufacturer() const { return manufacturer; }
    string getModel() const { return model; }
    bool getPowerStatus() const { return isPoweredOn; }
    time_t getPowerOnTime() const { return powerOnTime; }

    virtual string toFileString() const {
        return getType() + "," + id + "," + name + "," + manufacturer + "," + model + "," +
            (isPoweredOn ? "1" : "0") + "," + to_string(powerOnTime);
    }

    virtual void fromFileString(const string& data) {
        SimpleArray<string> tokens;
        string token;
        istringstream tokenStream(data);

        while (getline(tokenStream, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.getSize() >= 6) {
            id = tokens[1];
            name = tokens[2];
            manufacturer = tokens[3];
            model = tokens[4];
            isPoweredOn = (tokens[5] == "1");
            if (tokens.getSize() > 6) {
                powerOnTime = stol(tokens[6]);
            }
        }
    }

    friend void displayNetworkSummary(const NetworkDevice& device);
    friend class NetworkSimulator;
};
int NetworkDevice::totalDevices = 0;
int NetworkDevice::activeDevices = 0;

void displayNetworkSummary(const NetworkDevice& device) {
    Console::setColor(Console::LIGHT_CYAN);
    cout << "\n=== NETWORK DEVICE SUMMARY ===" << endl;
    Console::setColor(Console::WHITE);
    cout << "Device Name: " << device.name << endl;
    cout << "ID: " << device.id << endl;
    cout << "Type: " << device.getType() << endl;
    cout << "Status: " << (device.isPoweredOn ? "ONLINE" : "OFFLINE") << endl;
    if (device.isPoweredOn) {
        cout << "Uptime: " << device.getUptime() << endl;
    }
    cout << "Total Devices in Network: " << NetworkDevice::totalDevices << endl;
    cout << "Active Devices: " << NetworkDevice::activeDevices << endl;
    Console::reset();
}

// ========== Enterprise Router (updated) ==========
class Router : public NetworkDevice {
    SimpleArray<string> connectedDevices;
    SimpleMap<string, string> routingTable;
    string firmware;
    bool firewallEnabled;
    int packetsForwarded;
    static int totalRouters;

public:
    Router(string name, string mfr = "Cisco", string mdl = "ISR-4000", string fw = "IOS-XE-17.06")
        : NetworkDevice(name, mfr, mdl), firmware(fw), firewallEnabled(true), packetsForwarded(0) {
        totalRouters++;
        Logger::log("INFO: Created router " + id);
    }
    int getRoutingTableSize() const { return routingTable.size(); }

    ~Router() {
        totalRouters--;
        Logger::log("INFO: Destroyed router " + id);
    }

    void addRoute(string network, string gateway) {
        routingTable[network] = gateway;
        Console::setColor(Console::YELLOW);
        cout << "[ROUTE] Added route to " << network << " via " << gateway << endl;
        Console::reset();
        Logger::log("INFO: Added route to " + network + " on router " + id);
    }

    void connectDevice(string devID) {
        bool found = false;
        for (int i = 0; i < connectedDevices.getSize(); i++) {
            if (connectedDevices[i] == devID) {
                found = true;
                break;
            }
        }
        if (!found) {
            connectedDevices.push_back(devID);
            Logger::log("INFO: Connected device " + devID + " to router " + id);
        }
    }

    void forwardPacket() {
        packetsForwarded++;
        Logger::log("INFO: Router " + id + " forwarded packet");
    }

    void forwardPacket(int count) {
        packetsForwarded += count;
        Console::setColor(Console::LIGHT_BLUE);
        cout << "[ROUTER] " << name << " forwarded " << count << " packets (Total: " << packetsForwarded << ")\n";
        Console::reset();
        Logger::log("INFO: Router " + id + " forwarded " + to_string(count) + " packets");
    }

    void displayInfo() const override {
        Console::setColor(Console::LIGHT_CYAN);
        cout << "\n[ROUTER] " << name << " (" << id << ")\n";
        Console::setColor(Console::WHITE);
        cout << "|- Manufacturer: " << manufacturer << endl;
        cout << "|- Model: " << model << endl;
        cout << "|- Firmware: " << firmware << endl;
        cout << "|- Status: " << (isPoweredOn ? "ONLINE" : "OFFLINE") << endl;
        cout << "|- Uptime: " << getUptime() << endl;
        cout << "|- Firewall: " << (firewallEnabled ? "ENABLED" : "DISABLED") << endl;
        cout << "|- Routes: " << routingTable.size() << endl;
        cout << "|- Connected devices: " << connectedDevices.getSize() << endl;
        cout << "`- Packets forwarded: " << packetsForwarded << endl;
        Console::reset();
    }

    void runDiagnostics() override {
        Console::setColor(Console::YELLOW);
        cout << "\nRunning diagnostics on " << name << "...\n";
        Console::sleep(500);
        cout << "1. Hardware check: OK\n";
        Console::sleep(300);
        cout << "2. Routing table: " << routingTable.size() << " valid routes\n";
        Console::sleep(200);
        cout << "3. Interfaces: " << connectedDevices.getSize() << " active\n";
        Console::setColor(Console::LIGHT_GREEN);
        cout << "All diagnostics passed!\n";
        Console::reset();
        Logger::log("INFO: Diagnostics passed for router " + id);
    }

    string getType() const override { return "Router"; }
    string getFirmware() const { return firmware; }
    bool getFirewallStatus() const { return firewallEnabled; }
    int getPacketsForwarded() const { return packetsForwarded; }

    static int getTotalRouters() { return totalRouters; }

    string toFileString() const override {
        string base = NetworkDevice::toFileString();
        base += "," + firmware + "," + (firewallEnabled ? "1" : "0") + "," + to_string(packetsForwarded);

        // Save routing table
        base += "," + to_string(routingTable.size());
        // Note: SimpleMap doesn't support iteration, so we can't save all routes in this implementation

        // Save connected devices
        base += "," + to_string(connectedDevices.getSize());
        for (int i = 0; i < connectedDevices.getSize(); i++) {
            base += "," + connectedDevices[i];
        }

        return base;
    }

    void fromFileString(const string& data) override {
        SimpleArray<string> tokens;
        string token;
        istringstream tokenStream(data);

        while (getline(tokenStream, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.getSize() >= 9) {
            NetworkDevice::fromFileString(data);
            firmware = tokens[7];
            firewallEnabled = (tokens[8] == "1");
            packetsForwarded = stoi(tokens[9]);

            // Load connected devices
            int devPos = 11;
            if (devPos < tokens.getSize()) {
                int devCount = stoi(tokens[devPos]);
                connectedDevices.clear();
                for (int i = 0; i < devCount; i++) {
                    if (devPos + 1 + i < tokens.getSize()) {
                        connectedDevices.push_back(tokens[devPos + 1 + i]);
                    }
                }
            }
        }
    }

    friend void analyzeRouterPerformance(const Router& router);
};
int Router::totalRouters = 0;

void analyzeRouterPerformance(const Router& router) {
    Console::setColor(Console::LIGHT_MAGENTA);
    cout << "\n=== ROUTER PERFORMANCE ANALYSIS ===" << endl;
    Console::setColor(Console::WHITE);
    cout << "Router Name: " << router.name << endl;
    cout << "Packets Forwarded: " << router.packetsForwarded << endl;
    cout << "Routes Configured: " << router.routingTable.size() << endl;
    cout << "Connected Devices: " << router.connectedDevices.getSize() << endl;

    double efficiency = (router.packetsForwarded > 0) ?
        (static_cast<double>(router.routingTable.size()) / router.packetsForwarded * 100) : 0;
    cout << "Routing Efficiency: " << fixed << setprecision(2) << efficiency << "%" << endl;

    if (efficiency > 75) {
        Console::setColor(Console::LIGHT_GREEN);
        cout << "Performance: EXCELLENT" << endl;
    }
    else if (efficiency > 50) {
        Console::setColor(Console::YELLOW);
        cout << "Performance: GOOD" << endl;
    }
    else {
        Console::setColor(Console::LIGHT_RED);
        cout << "Performance: NEEDS IMPROVEMENT" << endl;
    }
    Console::reset();

    Logger::log("INFO: Performance analysis for router " + router.id +
        " - Efficiency: " + to_string(efficiency) + "%");
}

// ========== Layer 3 Switch (updated) ==========
class Switch : public NetworkDevice {
public:
    struct Port {
        string connectedDevice;
        bool isActive;
        int speed;

        Port() : connectedDevice(""), isActive(false), speed(0) {}
        Port(const string& dev, bool active, int spd)
            : connectedDevice(dev), isActive(active), speed(spd) {
        }
    };

public:
    SimpleArray<Port> ports;
    bool spanningTreeEnabled;
    int framesForwarded;
    static int totalSwitches;

    int countActivePorts() const {
        int count = 0;
        for (int i = 0; i < ports.getSize(); i++) {
            if (ports[i].isActive) count++;
        }
        return count;
    }

    int countHighSpeedPorts(int minSpeed = 1000) const {
        int count = 0;
        for (int i = 0; i < ports.getSize(); i++) {
            if (ports[i].isActive && ports[i].speed >= minSpeed) count++;
        }
        return count;
    }

public:
    Switch(string name, int portCount = 48, string mfr = "Juniper", string mdl = "EX4300")
        : NetworkDevice(name, mfr, mdl),
        ports(portCount),
        spanningTreeEnabled(true),
        framesForwarded(0) {
        totalSwitches++;
        Logger::log("INFO: Created switch " + getID() + " with " + to_string(portCount) + " ports");
    }

    ~Switch() {
        totalSwitches--;
        Logger::log("INFO: Destroyed switch " + getID());
    }

    void connectDevice(int portNum, string devID, int speed = 1000) {
        if (portNum >= 0 && portNum < ports.getSize()) {
            ports[portNum] = Port(devID, true, speed);
            Logger::log("INFO: Connected device " + devID + " to switch " + getID() + " port " + to_string(portNum));
        }
    }

    void forwardFrame() {
        framesForwarded++;
        Logger::log("INFO: Switch " + getID() + " forwarded frame");
    }

    void forwardFrame(int frameCount) {
        framesForwarded += frameCount;
        Console::setColor(Console::LIGHT_BLUE);
        cout << "[SWITCH] " << getName() << " forwarded " << frameCount << " frames (Total: " << framesForwarded << ")\n";
        Console::reset();
        Logger::log("INFO: Switch " + getID() + " forwarded " + to_string(frameCount) + " frames");
    }

    void displayInfo() const override {
        int activePorts = getActivePortCount();
        Console::setColor(Console::LIGHT_MAGENTA);
        cout << "\n[SWITCH] " << getName() << " (" << getID() << ")\n";
        Console::setColor(Console::WHITE);
        cout << "|- Manufacturer: " << getManufacturer() << endl;
        cout << "|- Model: " << getModel() << endl;
        cout << "|- Status: " << (isPoweredOn ? "ONLINE" : "OFFLINE") << endl;
        cout << "|- Uptime: " << getUptime() << endl;
        cout << "|- Ports: " << getPortCount() << " (" << activePorts << " active)\n";
        cout << "|- STP: " << (spanningTreeEnabled ? "ENABLED" : "DISABLED") << endl;
        cout << "`- Frames forwarded: " << framesForwarded << endl;
        Console::reset();
    }

    void runDiagnostics() override {
        Console::setColor(Console::YELLOW);
        cout << "\nRunning diagnostics on " << getName() << "...\n";
        Console::sleep(500);
        cout << "1. Backplane test: OK\n";
        Console::sleep(300);
        cout << "2. Port status: " << getActivePortCount() << "/" << getPortCount() << " active\n";
        Console::sleep(200);
        cout << "3. MAC table: Operational\n";
        Console::setColor(Console::LIGHT_GREEN);
        cout << "All diagnostics passed!\n";
        Console::reset();
        Logger::log("INFO: Diagnostics passed for switch " + getID());
    }

    string getType() const override { return "Switch"; }
    bool getSpanningTreeStatus() const { return spanningTreeEnabled; }
    int getFramesForwarded() const { return framesForwarded; }
    int getPortCount() const { return ports.getSize(); }
    int getActivePortCount() const { return countActivePorts(); }
    int getHighSpeedPortCount(int minSpeed = 1000) const { return countHighSpeedPorts(minSpeed); }

    static int getTotalSwitches() { return totalSwitches; }

    string toFileString() const override {
        string base = NetworkDevice::toFileString();
        base = base + "," + (spanningTreeEnabled ? "1" : "0") + "," + to_string(framesForwarded);

        base = base + "," + to_string(ports.getSize());
        for (int i = 0; i < ports.getSize(); i++) {
            base = base + "," + (ports[i].isActive ? "1" : "0") + "," + to_string(ports[i].speed) + "," + ports[i].connectedDevice;
        }

        return base;
    }

    void fromFileString(const string& data) override {
        SimpleArray<string> tokens;
        string token;
        istringstream tokenStream(data);

        while (getline(tokenStream, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.getSize() >= 8) {
            NetworkDevice::fromFileString(data);
            spanningTreeEnabled = (tokens[7] == "1");
            framesForwarded = stoi(tokens[8]);

            int portCount = stoi(tokens[9]);
            SimpleArray<Port> newPorts(portCount);

            int tokenPos = 10;
            for (int i = 0; i < portCount && tokenPos + 2 < tokens.getSize(); i++) {
                newPorts[i] = Port(
                    tokens[tokenPos + 2],
                    tokens[tokenPos] == "1",
                    stoi(tokens[tokenPos + 1])
                );
                tokenPos += 3;
            }

            ports = std::move(newPorts);
        }
    }
};

int Switch::totalSwitches = 0;

void checkSwitchPorts(const Switch& sw) {
    Console::setColor(Console::LIGHT_CYAN);
    cout << "\n=== SWITCH PORT ANALYSIS ===" << endl;
    Console::setColor(Console::WHITE);
    cout << "Switch Name: " << sw.getName() << endl;
    cout << "Total Ports: " << sw.getPortCount() << endl;
    cout << "Active Ports: " << sw.getActivePortCount() << endl;

    int highSpeedPorts = sw.getHighSpeedPortCount();

    cout << "High-Speed Ports (1Gbps+): " << highSpeedPorts << endl;
    double utilization = (sw.getPortCount() > 0) ?
        (static_cast<double>(sw.getActivePortCount()) / sw.getPortCount()) * 100 : 0;
    cout << "Port Utilization: " << fixed << setprecision(2) << utilization << "%" << endl;

    if (utilization > 80) {
        Console::setColor(Console::LIGHT_RED);
        cout << "Warning: High port utilization!" << endl;
    }
    else if (utilization > 50) {
        Console::setColor(Console::YELLOW);
        cout << "Notice: Moderate port utilization" << endl;
    }
    else {
        Console::setColor(Console::LIGHT_GREEN);
        cout << "Status: Healthy port utilization" << endl;
    }
    Console::reset();

    Logger::log("INFO: Port analysis for switch " + sw.getID() +
        " - Utilization: " + to_string(utilization) + "%");
}


// ========== Enterprise Firewall (updated) ==========
// ========== Enterprise Firewall ==========
class Firewall : public NetworkDevice {
    SimpleMap<string, bool> securityRules;
    bool idsEnabled;
    int blockedAttempts;
    static int totalFirewalls;

public:
    Firewall(string name, string mfr = "Palo Alto", string mdl = "PA-5200")
        : NetworkDevice(name, mfr, mdl), idsEnabled(true), blockedAttempts(0) {
        securityRules.insert("HTTP", true);
        securityRules.insert("HTTPS", true);
        securityRules.insert("SSH", true);
        securityRules.insert("FTP", false);
        totalFirewalls++;
        Logger::log("INFO: Created firewall " + id);
    }

    ~Firewall() {
        totalFirewalls--;
        Logger::log("INFO: Destroyed firewall " + id);
    }
    int getSecurityRulesCount() const { return securityRules.size(); }


    void addRule(string service, bool allow) {
        securityRules.insert(service, allow);
        Logger::log("INFO: Added rule for " + service + " on firewall " + id +
            " (" + (allow ? "ALLOW" : "DENY") + ")");
    }

    void blockAttack() {
        blockedAttempts++;
        Logger::log("INFO: Firewall " + id + " blocked attack");
    }

    void blockAttack(int count) {
        blockedAttempts += count;
        Console::setColor(Console::LIGHT_RED);
        cout << "[FIREWALL] " << name << " blocked " << count << " attacks (Total: " << blockedAttempts << ")\n";
        Console::reset();
        Logger::log("INFO: Firewall " + id + " blocked " + to_string(count) + " attacks");
    }

    void displayInfo() const override {
        Console::setColor(Console::LIGHT_RED);
        cout << "\n[FIREWALL] " << name << " (" << id << ")\n";
        Console::setColor(Console::WHITE);
        cout << "|- Manufacturer: " << manufacturer << endl;
        cout << "|- Model: " << model << endl;
        cout << "|- Status: " << (isPoweredOn ? "ONLINE" : "OFFLINE") << endl;
        cout << "|- Uptime: " << getUptime() << endl;
        cout << "|- IDS: " << (idsEnabled ? "ENABLED" : "DISABLED") << endl;
        cout << "|- Security rules: " << securityRules.size() << endl;
        cout << "`- Attacks blocked: " << blockedAttempts << endl;
        Console::reset();
    }

    void runDiagnostics() override {
        Console::setColor(Console::YELLOW);
        cout << "\nRunning diagnostics on " << name << "...\n";
        Console::sleep(500);
        cout << "1. Policy check: OK\n";
        Console::sleep(300);
        cout << "2. Threat detection: ACTIVE\n";
        Console::sleep(200);
        cout << "3. Packet inspection: OPERATIONAL\n";
        Console::setColor(Console::LIGHT_GREEN);
        cout << "All diagnostics passed!\n";
        Console::reset();
        Logger::log("INFO: Diagnostics passed for firewall " + id);
    }

    string getType() const override { return "Firewall"; }
    bool getIdsStatus() const { return idsEnabled; }
    int getBlockedAttempts() const { return blockedAttempts; }

    static int getTotalFirewalls() { return totalFirewalls; }

    string toFileString() const override {
        string base = NetworkDevice::toFileString();
        base = base + "," + (idsEnabled ? "1" : "0") + "," + to_string(blockedAttempts);

        // Save security rules
        base += "," + to_string(securityRules.size());
        // Note: SimpleMap doesn't support iteration, so we can't save all rules in this implementation

        return base;
    }

    void fromFileString(const string& data) override {
        SimpleArray<string> tokens;
        string token;
        istringstream tokenStream(data);

        while (getline(tokenStream, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.getSize() >= 8) {
            NetworkDevice::fromFileString(data);
            idsEnabled = (tokens[7] == "1");
            blockedAttempts = stoi(tokens[8]);

            // Load security rules if available
            if (tokens.getSize() > 9) {
                int ruleCount = stoi(tokens[9]);
                int tokenPos = 10;

                for (int i = 0; i < ruleCount && tokenPos + 1 < tokens.getSize(); i++) {
                    string service = tokens[tokenPos];
                    bool allow = (tokens[tokenPos + 1] == "1");
                    securityRules.insert(service, allow);
                    tokenPos += 2;
                }
            }
        }
    }
};
int Firewall::totalFirewalls = 0;

// ========== Network Simulation System (updated) ==========
class NetworkSimulator {
    SimpleArray<NetworkDevice*> devices;
    string adminPassword = "admin123";
    const string CONFIG_FILE = "network_config.cfg";
    DatabaseConnector dbConnector;  // Add database connector
    bool dbConnected = false;

    // Validation functions
    static bool validateNotEmpty(const string& input) {
        if (input.empty()) {
            Console::showError("This field cannot be empty");
            return false;
        }
        return true;
    }


    static bool validatePositiveNumber(const string& input) {
        if (input.empty()) {
            Console::showError("Please enter a number");
            return false;
        }
        for (int i = 0; i < input.length(); i++) {
            if (!isdigit(input[i])) {
                Console::showError("Please enter a valid number");
                return false;
            }
        }
        return true;
    }

    static bool validatePortCount(const string& input) {
        if (!validatePositiveNumber(input)) return false;
        int ports = stoi(input);
        if (ports <= 0 || ports > 128) {
            Console::showError("Port count must be between 1-128");
            return false;
        }
        return true;
    }
    void runDatabaseProject() {
        QueryExecutor executor;
        executor.run();
    }

    string getValidInput(const string& prompt, const string& defaultValue = "",
        bool (*validator)(const string&) = nullptr) {
        string input;
        while (true) {
            cout << prompt;
            if (!defaultValue.empty()) cout << " (" << defaultValue << ")";
            cout << ": ";

            getline(cin, input);
            input = input.empty() ? defaultValue : input;

            if (!validator || validator(input)) {
                return input;
            }
        }
    }

    void pressEnterToContinue() {
        cout << "\nPress Enter to continue...";
        cin.ignore();
    }

    bool authenticateAdmin() {
        string password;
        Console::setColor(Console::LIGHT_MAGENTA);
        cout << "\nEnter admin password: ";
        Console::reset();

        // Simple password masking
        char ch;
        while ((ch = _getch()) != '\r') { // '\r' is Enter key
            if (ch == '\b') { // Backspace
                if (!password.empty()) {
                    password.pop_back();
                    cout << "\b \b";
                }
            }
            else {
                password.push_back(ch);
                cout << '*';
            }
        }
        cout << endl;

        if (password == adminPassword) {
            Logger::log("INFO: Admin authentication successful");
            return true;
        }
        else {
            Console::showError("Invalid admin password");
            Logger::log("WARNING: Failed admin authentication attempt");
            return false;
        }
    }
    bool connectToDatabase() {
        if (dbConnected) return true;

        Console::drawSubHeader("DATABASE CONNECTION");
        string server = getValidInput("Enter database server", "");
        string database = getValidInput("Enter database name", "NetworkSimulatorDB");

        if (dbConnector.connect(server, database)) {
            dbConnected = true;
            Console::showSuccess("Connected to database successfully!");
            Logger::log("INFO: Connected to database " + database + " on server " + server);
            return true;
        }
        return false;
    }

    void createDatabaseTable() {
        if (!dbConnected) return;

        string createTable =
            "IF NOT EXISTS (SELECT * FROM sysobjects WHERE name='NetworkDevices' AND xtype='U') "
            "CREATE TABLE NetworkDevices ("
            "DeviceID VARCHAR(20) PRIMARY KEY, "
            "DeviceType VARCHAR(20) NOT NULL, "
            "DeviceName VARCHAR(100) NOT NULL, "
            "Manufacturer VARCHAR(50), "
            "Model VARCHAR(50), "
            "IsPoweredOn BIT, "
            "PowerOnTime BIGINT, "
            "FullDeviceData VARCHAR(MAX) NOT NULL)";

        if (dbConnector.executeQuery(createTable)) {
            Console::showInfo("Database table created/verified");
        }
    }

    void saveToDatabase() {
        if (!dbConnected) return;

        // Clear existing data
        dbConnector.executeQuery("DELETE FROM NetworkDevices");

        for (int i = 0; i < devices.getSize(); i++) {
            NetworkDevice* dev = devices[i];
            string fullData = dev->toFileString();

            stringstream query;
            query << "INSERT INTO NetworkDevices (DeviceID, DeviceType, DeviceName, Manufacturer, Model, IsPoweredOn, PowerOnTime, FullDeviceData) VALUES ('"
                << dev->getID() << "', '"
                << dev->getType() << "', '"
                << dev->getName() << "', '"
                << dev->getManufacturer() << "', '"
                << dev->getModel() << "', "
                << (dev->getPowerStatus() ? 1 : 0) << ", "
                << dev->getPowerOnTime() << ", '"
                << fullData << "')";

            if (!dbConnector.executeQuery(query.str())) {
                Console::showError("Failed to insert device: " + dev->getID());
            }
        }
        Console::showSuccess("Saved " + to_string(devices.getSize()) + " devices to database");
    }
public:
    NetworkSimulator() {
        Logger::clearLog();
        Logger::log("INFO: Network Simulator initialized");
    }

    ~NetworkSimulator() {
        for (int i = 0; i < devices.getSize(); i++) {
            delete devices[i];
        }
        Logger::log("INFO: Network Simulator shutdown");
    }

    void run() {
        while (true) {
            Console::clear();
            Console::drawHeader("ENTERPRISE NETWORK SIMULATOR");

            SimpleArray<string> mainMenu;
            mainMenu.push_back("Manage Devices");
            mainMenu.push_back("Simulate Network Operations");
            mainMenu.push_back("Run Diagnostics");
            mainMenu.push_back("View Network Statistics");
            mainMenu.push_back("Admin Functions");
            mainMenu.push_back("Help");
            mainMenu.push_back("Database Project");  // NEW OPTION
            mainMenu.push_back("Exit");              // Changed from 7 to 8

            Console::drawMenuBox(mainMenu);

            // Update prompt to 1-8
            string choice = getValidInput("Select option (1-8)", "1", validatePositiveNumber);
            int option = stoi(choice);
            switch (option) {
            case 1: deviceManagementMenu(); break;
            case 2: simulationMenu(); break;
            case 3: diagnosticsMenu(); break;
            case 4: statisticsMenu(); break;
            case 5: adminMenu(); break;
            case 6: helpMenu(); break;
            case 7: runDatabaseProject(); break;  // NEW CASE
            case 8: return;                       // EXIT
            default: Console::showError("Invalid option"); break;
            }
        }
    }

private:
    void deviceManagementMenu() {
        while (true) {
            Console::clear();
            Console::drawHeader("DEVICE MANAGEMENT");

            SimpleArray<string> menu;
            menu.push_back("Create New Device");
            menu.push_back("List All Devices");
            menu.push_back("View Device Details");
            menu.push_back("Power On/Off Device");
            menu.push_back("Connect Devices");
            menu.push_back("Back to Main Menu");

            Console::drawMenuBox(menu);

            string choice = getValidInput("Select option (1-6)", "1", validatePositiveNumber);
            int option = stoi(choice);

            switch (option) {
            case 1: createDevice(); break;
            case 2: listDevices(); break;
            case 3: viewDeviceDetails(); break;
            case 4: toggleDevicePower(); break;
            case 5: connectDevices(); break;
            case 6: return;
            default: Console::showError("Invalid option"); break;
            }

            pressEnterToContinue();
        }
    }

    void createDevice() {
        Console::clear();
        Console::drawHeader("CREATE NEW DEVICE");

        SimpleArray<string> types;
        types.push_back("Router");
        types.push_back("Switch");
        types.push_back("Firewall");
        types.push_back("Cancel");

        Console::drawMenuBox(types);

        string choice = getValidInput("Select device type (1-4)", "1", validatePositiveNumber);
        int option = stoi(choice);

        if (option == 4) return;

        string name = getValidInput("Enter device name", "", validateNotEmpty);
        string manufacturer = getValidInput("Enter manufacturer", "Cisco");
        string model = getValidInput("Enter model", "");

        NetworkDevice* newDevice = nullptr;

        switch (option) {
        case 1: {
            string firmware = getValidInput("Enter firmware version", "IOS-XE-17.06");
            newDevice = new Router(name, manufacturer, model, firmware);
            break;
        }
        case 2: {
            string ports = getValidInput("Enter number of ports", "48", validatePortCount);
            newDevice = new Switch(name, stoi(ports), manufacturer, model);
            break;
        }
        case 3: {
            newDevice = new Firewall(name, manufacturer, model);
            break;
        }
        }

        if (newDevice) {
            devices.push_back(newDevice);
            Console::showSuccess("Device created successfully!");
            Logger::log("INFO: Created new " + newDevice->getType() + ": " + name);
        }
    }

    void listDevices() {
        Console::clear();
        Console::drawHeader("DEVICE LIST");

        if (devices.isEmpty()) {
            Console::showInfo("No devices in the network");
            return;
        }

        Console::setColor(Console::LIGHT_CYAN);
        // Increased ID width to 11, added space between columns
        cout << left << setw(11) << "ID"
            << setw(16) << "Type"
            << setw(21) << "Name"
            << setw(10) << "Status" << endl;
        cout << string(58, '-') << endl;  // Increased separator length

        for (int i = 0; i < devices.getSize(); i++) {
            Console::setColor(Console::WHITE);
            // Increased ID width to 11
            cout << left << setw(11) << devices[i]->getID()
                << setw(16) << devices[i]->getType()
                << setw(21) << devices[i]->getName();

            if (devices[i]->getPowerStatus()) {
                Console::setColor(Console::LIGHT_GREEN);
                cout << setw(10) << "ONLINE";
            }
            else {
                Console::setColor(Console::LIGHT_RED);
                cout << setw(10) << "OFFLINE";
            }
            cout << endl;
        }

        Console::reset();
        cout << "\nTotal devices: " << devices.getSize() << endl;
    }
    void viewDeviceDetails() {
        listDevices();
        if (devices.isEmpty()) return;

        string id = getValidInput("\nEnter device ID to view", "", validateNotEmpty);

        NetworkDevice* foundDevice = nullptr;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getID() == id) {
                foundDevice = devices[i];
                break;
            }
        }

        if (foundDevice) {
            foundDevice->displayInfo();
        }
        else {
            Console::showError("Device not found");
        }
    }

    void toggleDevicePower() {
        listDevices();
        if (devices.isEmpty()) return;

        string id = getValidInput("\nEnter device ID to toggle power", "", validateNotEmpty);

        NetworkDevice* foundDevice = nullptr;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getID() == id) {
                foundDevice = devices[i];
                break;
            }
        }

        if (foundDevice) {
            if (foundDevice->getPowerStatus()) {
                foundDevice->powerOff();
            }
            else {
                foundDevice->powerOn();
            }
        }
        else {
            Console::showError("Device not found");
        }
    }

    void connectDevices() {
        listDevices();
        if (devices.getSize() < 2) {
            Console::showError("Need at least 2 devices to connect");
            return;
        }

        string id1 = getValidInput("\nEnter first device ID", "", validateNotEmpty);
        string id2 = getValidInput("Enter second device ID", "", validateNotEmpty);

        NetworkDevice* device1 = nullptr;
        NetworkDevice* device2 = nullptr;

        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getID() == id1) {
                device1 = devices[i];
            }
            if (devices[i]->getID() == id2) {
                device2 = devices[i];
            }
        }

        if (!device1 || !device2) {
            Console::showError("One or both devices not found");
            return;
        }

        // Check if devices are powered on
        if (!device1->getPowerStatus() || !device2->getPowerStatus()) {
            Console::showError("Both devices must be powered on to connect");
            return;
        }

        // Special handling for switch connections
        if (device1->getType() == "Switch" && device2->getType() != "Switch") {
            int portCount = dynamic_cast<Switch*>(device1)->getPortCount();
            string port = getValidInput("Enter port number on switch (0-" + to_string(portCount - 1) + ")",
                "0", validatePositiveNumber);
            dynamic_cast<Switch*>(device1)->connectDevice(stoi(port), device2->getID());
            Console::showSuccess("Connected " + device2->getName() + " to switch port " + port);
        }
        else if (device2->getType() == "Switch" && device1->getType() != "Switch") {
            int portCount = dynamic_cast<Switch*>(device2)->getPortCount();
            string port = getValidInput("Enter port number on switch (0-" + to_string(portCount - 1) + ")",
                "0", validatePositiveNumber);
            dynamic_cast<Switch*>(device2)->connectDevice(stoi(port), device1->getID());
            Console::showSuccess("Connected " + device1->getName() + " to switch port " + port);
        }
        else {
            // Generic connection for other device types
            if (device1->getType() == "Router") {
                dynamic_cast<Router*>(device1)->connectDevice(device2->getID());
            }
            if (device2->getType() == "Router") {
                dynamic_cast<Router*>(device2)->connectDevice(device1->getID());
            }
            Console::showSuccess("Connected " + device1->getName() + " and " + device2->getName());
        }
    }

    void simulationMenu() {
        while (true) {
            Console::clear();
            Console::drawHeader("NETWORK SIMULATION");

            SimpleArray<string> menu;
            menu.push_back("Send Network Traffic");
            menu.push_back("Simulate Router Operations");
            menu.push_back("Simulate Switch Operations");
            menu.push_back("Simulate Firewall Operations");
            menu.push_back("Run Complete Simulation");
            menu.push_back("Back to Main Menu");

            Console::drawMenuBox(menu);

            string choice = getValidInput("Select option (1-6)", "1", validatePositiveNumber);
            int option = stoi(choice);

            switch (option) {
            case 1: simulateTraffic(); break;
            case 2: simulateRouterOps(); break;
            case 3: simulateSwitchOps(); break;
            case 4: simulateFirewallOps(); break;
            case 5: runCompleteSimulation(); break;
            case 6: return;
            default: Console::showError("Invalid option"); break;
            }

            pressEnterToContinue();
        }
    }

    void simulateTraffic() {
        Console::clear();
        Console::drawHeader("SIMULATE NETWORK TRAFFIC");

        if (devices.isEmpty()) {
            Console::showError("No devices to simulate traffic");
            return;
        }

        string countStr = getValidInput("Enter number of packets to simulate", "10", validatePositiveNumber);
        int count = stoi(countStr);

        Console::setColor(Console::LIGHT_BLUE);
        cout << "\nSimulating " << count << " packets across network...\n";

        for (int i = 0; i < count; i++) {
            Console::sleep(100);
            Console::drawProgressBar((i + 1) * 100 / count);

            // Randomly select a device to process traffic
            if (!devices.isEmpty()) {
                int idx = rand() % devices.getSize();
                string type = devices[idx]->getType();

                if (type == "Router") {
                    dynamic_cast<Router*>(devices[idx])->forwardPacket(1);
                }
                else if (type == "Switch") {
                    dynamic_cast<Switch*>(devices[idx])->forwardFrame(1);
                }
                else if (type == "Firewall") {
                    if (rand() % 5 == 0) { // 20% chance of attack
                        dynamic_cast<Firewall*>(devices[idx])->blockAttack(1);
                    }
                }
            }
        }

        Console::showSuccess("\nTraffic simulation completed");
    }

    void simulateRouterOps() {
        Console::clear();
        Console::drawHeader("SIMULATE ROUTER OPERATIONS");

        SimpleArray<Router*> routers;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getType() == "Router") {
                routers.push_back(dynamic_cast<Router*>(devices[i]));
            }
        }

        if (routers.isEmpty()) {
            Console::showError("No routers in the network");
            return;
        }

        string countStr = getValidInput("Enter number of operations to simulate", "5", validatePositiveNumber);
        int count = stoi(countStr);

        for (int i = 0; i < count; i++) {
            Router* router = routers[rand() % routers.getSize()];

            // Random operation
            int op = rand() % 3;
            switch (op) {
            case 0: {
                // Add route
                string network = to_string(rand() % 256) + "." + to_string(rand() % 256) + ".0.0";
                string gateway = "192.168." + to_string(rand() % 256) + ".1";
                router->addRoute(network, gateway);
                break;
            }
            case 1: {
                // Forward packets
                int packets = 1 + rand() % 10;
                router->forwardPacket(packets);
                break;
            }
            case 2: {
                // Connect to random device
                if (!devices.isEmpty()) {
                    NetworkDevice* other = devices[rand() % devices.getSize()];
                    if (other != router) {
                        router->connectDevice(other->getID());
                        Console::showInfo("Connected " + router->getName() + " to " + other->getName());
                    }
                }
                break;
            }
            }
            Console::sleep(500);
        }
    }

    void simulateSwitchOps() {
        Console::clear();
        Console::drawHeader("SIMULATE SWITCH OPERATIONS");

        SimpleArray<Switch*> switches;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getType() == "Switch") {
                switches.push_back(dynamic_cast<Switch*>(devices[i]));
            }
        }

        if (switches.isEmpty()) {
            Console::showError("No switches in the network");
            return;
        }

        string countStr = getValidInput("Enter number of operations to simulate", "5", validatePositiveNumber);
        int count = stoi(countStr);

        for (int i = 0; i < count; i++) {
            Switch* sw = switches[rand() % switches.getSize()];

            // Random operation
            int op = rand() % 3;
            switch (op) {
            case 0: {
                // Forward frames
                int frames = 1 + rand() % 10;
                sw->forwardFrame(frames);
                break;
            }
            case 1: {
                // Connect to random device
                if (!devices.isEmpty()) {
                    NetworkDevice* other = devices[rand() % devices.getSize()];
                    if (other != sw) {
                        int port = rand() % sw->getPortCount();
                        sw->connectDevice(port, other->getID());
                        Console::showInfo("Connected " + other->getName() + " to " +
                            sw->getName() + " port " + to_string(port));
                    }
                }
                break;
            }
            case 2: {
                // Toggle spanning tree
                bool newState = !sw->getSpanningTreeStatus();
                Console::showInfo((newState ? "Enabled" : "Disabled") +
                    string(" spanning tree on ") + sw->getName());
                break;
            }
            }
            Console::sleep(500);
        }
    }

    void simulateFirewallOps() {
        Console::clear();
        Console::drawHeader("SIMULATE FIREWALL OPERATIONS");

        SimpleArray<Firewall*> firewalls;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getType() == "Firewall") {
                firewalls.push_back(dynamic_cast<Firewall*>(devices[i]));
            }
        }

        if (firewalls.isEmpty()) {
            Console::showError("No firewalls in the network");
            return;
        }

        string countStr = getValidInput("Enter number of operations to simulate", "5", validatePositiveNumber);
        int count = stoi(countStr);

        for (int i = 0; i < count; i++) {
            Firewall* fw = firewalls[rand() % firewalls.getSize()];

            // Random operation
            int op = rand() % 3;
            switch (op) {
            case 0: {
                // Block attack
                int attacks = 1 + rand() % 5;
                fw->blockAttack(attacks);
                break;
            }
            case 1: {
                // Add rule
                SimpleArray<string> services;
                services.push_back("HTTP");
                services.push_back("HTTPS");
                services.push_back("SSH");
                services.push_back("FTP");
                services.push_back("DNS");
                services.push_back("SMTP");
                services.push_back("RDP");
                string service = services[rand() % services.getSize()];
                bool allow = rand() % 2 == 0;
                fw->addRule(service, allow);
                Console::showInfo((allow ? "Allowed" : "Blocked") +
                    string(" service ") + service + " on " + fw->getName());
                break;
            }
            case 2: {
                // Toggle IDS
                bool newState = !fw->getIdsStatus();
                Console::showInfo((newState ? "Enabled" : "Disabled") +
                    string(" IDS on ") + fw->getName());
                break;
            }
            }
            Console::sleep(500);
        }
    }

    void runCompleteSimulation() {
        Console::clear();
        Console::drawHeader("COMPLETE NETWORK SIMULATION");

        string durationStr = getValidInput("Enter simulation duration (seconds)", "10", validatePositiveNumber);
        int duration = stoi(durationStr);

        Console::setColor(Console::LIGHT_MAGENTA);
        cout << "\nRunning complete network simulation for " << duration << " seconds...\n";
        Console::reset();

        time_t startTime = time(nullptr);
        while (difftime(time(nullptr), startTime) < duration) {
            // Randomly select a simulation type
            int simType = rand() % 4;
            switch (simType) {
            case 0: simulateTraffic(); break;
            case 1: simulateRouterOps(); break;
            case 2: simulateSwitchOps(); break;
            case 3: simulateFirewallOps(); break;
            }
            Console::sleep(1000);
        }

        Console::showSuccess("\nSimulation completed successfully");
    }

    void diagnosticsMenu() {
        while (true) {
            Console::clear();
            Console::drawHeader("NETWORK DIAGNOSTICS");

            SimpleArray<string> menu;
            menu.push_back("Run Device Diagnostics");
            menu.push_back("Run Detailed Diagnostics");
            menu.push_back("Check Network Health");
            menu.push_back("View System Logs");
            menu.push_back("Back to Main Menu");

            Console::drawMenuBox(menu);

            string choice = getValidInput("Select option (1-5)", "1", validatePositiveNumber);
            int option = stoi(choice);

            switch (option) {
            case 1: runDeviceDiagnostics(false); break;
            case 2: runDeviceDiagnostics(true); break;
            case 3: checkNetworkHealth(); break;
            case 4: Logger::viewLog(); break;
            case 5: return;
            default: Console::showError("Invalid option"); break;
            }

            pressEnterToContinue();
        }
    }

    void runDeviceDiagnostics(bool detailed) {
        listDevices();
        if (devices.isEmpty()) return;

        string id = getValidInput("\nEnter device ID to diagnose", "", validateNotEmpty);

        NetworkDevice* foundDevice = nullptr;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getID() == id) {
                foundDevice = devices[i];
                break;
            }
        }

        if (foundDevice) {
            foundDevice->runDiagnostics(detailed);
        }
        else {
            Console::showError("Device not found");
        }
    }

    void checkNetworkHealth() {
        Console::clear();
        Console::drawHeader("NETWORK HEALTH CHECK");

        if (devices.isEmpty()) {
            Console::showError("No devices in the network");
            return;
        }

        Console::setColor(Console::LIGHT_CYAN);
        cout << "\nChecking network health...\n";

        int onlineDevices = 0;
        int issuesFound = 0;

        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getPowerStatus()) {
                onlineDevices++;

                // Check for potential issues
                if (devices[i]->getType() == "Router") {
                    Router* r = dynamic_cast<Router*>(devices[i]);
                    if (r->getPacketsForwarded() == 0) {
                        Console::showWarning(devices[i]->getName() + " has not forwarded any packets");
                        issuesFound++;
                    }
                }
                else if (devices[i]->getType() == "Switch") {
                    Switch* s = dynamic_cast<Switch*>(devices[i]);
                    if (s->getFramesForwarded() == 0) {
                        Console::showWarning(devices[i]->getName() + " has not forwarded any frames");
                        issuesFound++;
                    }
                }
                else if (devices[i]->getType() == "Firewall") {
                    Firewall* f = dynamic_cast<Firewall*>(devices[i]);
                    if (!f->getIdsStatus()) {
                        Console::showWarning(devices[i]->getName() + " has IDS disabled");
                        issuesFound++;
                    }
                }
            }
        }

        double onlinePercentage = (devices.getSize() > 0) ?
            (static_cast<double>(onlineDevices) / devices.getSize()) * 100 : 0;

        Console::setColor(Console::LIGHT_GREEN);
        cout << "\nNetwork Health Summary:\n";
        cout << "Online devices: " << onlineDevices << "/" << devices.getSize()
            << " (" << fixed << setprecision(1) << onlinePercentage << "%)\n";
        cout << "Issues detected: " << issuesFound << endl;

        if (onlinePercentage < 50) {
            Console::showError("CRITICAL: More than half of devices are offline!");
        }
        else if (issuesFound > 3) {
            Console::showWarning("WARNING: Multiple issues detected in network");
        }
        else if (onlinePercentage == 100 && issuesFound == 0) {
            Console::showSuccess("Network is in optimal condition");
        }
        else {
            Console::showInfo("Network is operational with minor issues");
        }

        Console::reset();
    }

    void statisticsMenu() {
        while (true) {
            Console::clear();
            Console::drawHeader("NETWORK STATISTICS");

            SimpleArray<string> menu;
            menu.push_back("View Device Statistics");
            menu.push_back("View Router Statistics");
            menu.push_back("View Switch Statistics");
            menu.push_back("View Firewall Statistics");
            menu.push_back("View Network Topology");
            menu.push_back("Back to Main Menu");

            Console::drawMenuBox(menu);

            string choice = getValidInput("Select option (1-6)", "1", validatePositiveNumber);
            int option = stoi(choice);

            switch (option) {
            case 1: viewDeviceStats(); break;
            case 2: viewRouterStats(); break;
            case 3: viewSwitchStats(); break;
            case 4: viewFirewallStats(); break;
            case 5: viewTopology(); break;
            case 6: return;
            default: Console::showError("Invalid option"); break;
            }

            pressEnterToContinue();
        }
    }

    void viewDeviceStats() {
        Console::clear();
        Console::drawHeader("DEVICE STATISTICS");

        if (devices.isEmpty()) {
            Console::showInfo("No devices in the network");
            return;
        }

        int routers = Router::getTotalRouters();
        int switches = Switch::getTotalSwitches();
        int firewalls = Firewall::getTotalFirewalls();
        int active = NetworkDevice::getActiveDevices();

        Console::setColor(Console::LIGHT_CYAN);
        cout << "\nNetwork Device Summary:\n";
        cout << string(40, '-') << endl;
        Console::setColor(Console::WHITE);
        cout << left << setw(20) << "Total Devices:" << devices.getSize() << endl;
        cout << left << setw(20) << "Active Devices:" << active << endl;
        cout << left << setw(20) << "Routers:" << routers << endl;
        cout << left << setw(20) << "Switches:" << switches << endl;
        cout << left << setw(20) << "Firewalls:" << firewalls << endl;

        // Device with longest uptime
        time_t longestUptime = 0;
        NetworkDevice* longestDevice = nullptr;

        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getPowerStatus()) {
                time_t uptime = time(nullptr) - devices[i]->getPowerOnTime();
                if (uptime > longestUptime) {
                    longestUptime = uptime;
                    longestDevice = devices[i];
                }
            }
        }

        if (longestDevice) {
            cout << left << setw(20) << "Longest Uptime:"
                << longestDevice->getName() << " (" << longestDevice->getUptime() << ")\n";
        }

        Console::reset();
    }

    void viewRouterStats() {
        Console::clear();
        Console::drawHeader("ROUTER STATISTICS");

        SimpleArray<Router*> routers;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getType() == "Router") {
                routers.push_back(dynamic_cast<Router*>(devices[i]));
            }
        }

        if (routers.isEmpty()) {
            Console::showInfo("No routers in the network");
            return;
        }

        Console::setColor(Console::LIGHT_CYAN);
        cout << "\nRouter Statistics:\n";
        cout << string(60, '-') << endl;
        Console::setColor(Console::WHITE);
        cout << left << setw(20) << "Name" << setw(15) << "Status"
            << setw(15) << "Packets" << setw(10) << "Routes" << endl;
        cout << string(60, '-') << endl;

        int totalPackets = 0;
        int totalRoutes = 0;

        for (int i = 0; i < routers.getSize(); i++) {
            cout << left << setw(20) << routers[i]->getName();

            if (routers[i]->getPowerStatus()) {
                Console::setColor(Console::LIGHT_GREEN);
                cout << setw(15) << "ONLINE";
            }
            else {
                Console::setColor(Console::LIGHT_RED);
                cout << setw(15) << "OFFLINE";
            }

            Console::setColor(Console::WHITE);
            cout << setw(15) << routers[i]->getPacketsForwarded()
                << setw(10) << routers[i]->getRoutingTableSize() << endl;

            if (routers[i]->getPowerStatus()) {
                totalPackets += routers[i]->getPacketsForwarded();
                totalRoutes += routers[i]->getRoutingTableSize();
            }
        }

        cout << string(60, '-') << endl;
        cout << left << setw(35) << "Totals (online devices only):"
            << totalPackets << " packets, " << totalRoutes << " routes\n";

        Console::reset();
    }

    void viewSwitchStats() {
        Console::clear();
        Console::drawHeader("SWITCH STATISTICS");

        SimpleArray<Switch*> switches;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getType() == "Switch") {
                switches.push_back(dynamic_cast<Switch*>(devices[i]));
            }
        }

        if (switches.isEmpty()) {
            Console::showInfo("No switches in the network");
            return;
        }

        Console::setColor(Console::LIGHT_CYAN);
        cout << "\nSwitch Statistics:\n";
        cout << string(60, '-') << endl;
        Console::setColor(Console::WHITE);
        cout << left << setw(20) << "Name" << setw(15) << "Status"
            << setw(15) << "Frames" << setw(10) << "Ports" << endl;
        cout << string(60, '-') << endl;

        int totalFrames = 0;
        int totalPorts = 0;
        int activePorts = 0;

        for (int i = 0; i < switches.getSize(); i++) {
            cout << left << setw(20) << switches[i]->getName();

            if (switches[i]->getPowerStatus()) {
                Console::setColor(Console::LIGHT_GREEN);
                cout << setw(15) << "ONLINE";
            }
            else {
                Console::setColor(Console::LIGHT_RED);
                cout << setw(15) << "OFFLINE";
            }

            Console::setColor(Console::WHITE);
            cout << setw(15) << switches[i]->getFramesForwarded()
                << setw(10) << switches[i]->getPortCount() << endl;

            if (switches[i]->getPowerStatus()) {
                totalFrames += switches[i]->getFramesForwarded();
                totalPorts += switches[i]->getPortCount();
                activePorts += switches[i]->countActivePorts();
            }
        }

        cout << string(60, '-') << endl;
        double portUtilization = (totalPorts > 0) ?
            (static_cast<double>(activePorts) / totalPorts * 100) : 0;

        cout << left << setw(35) << "Totals (online devices only):"
            << totalFrames << " frames, " << activePorts << "/" << totalPorts
            << " ports active (" << fixed << setprecision(1) << portUtilization << "%)\n";

        Console::reset();
    }

    void viewFirewallStats() {
        Console::clear();
        Console::drawHeader("FIREWALL STATISTICS");

        SimpleArray<Firewall*> firewalls;
        for (int i = 0; i < devices.getSize(); i++) {
            if (devices[i]->getType() == "Firewall") {
                firewalls.push_back(dynamic_cast<Firewall*>(devices[i]));
            }
        }

        if (firewalls.isEmpty()) {
            Console::showInfo("No firewalls in the network");
            return;
        }

        Console::setColor(Console::LIGHT_CYAN);
        cout << "\nFirewall Statistics:\n";
        cout << string(60, '-') << endl;
        Console::setColor(Console::WHITE);
        cout << left << setw(20) << "Name" << setw(15) << "Status"
            << setw(15) << "Blocks" << setw(10) << "Rules" << endl;
        cout << string(60, '-') << endl;

        int totalBlocks = 0;
        int totalRules = 0;

        for (int i = 0; i < firewalls.getSize(); i++) {
            cout << left << setw(20) << firewalls[i]->getName();

            if (firewalls[i]->getPowerStatus()) {
                Console::setColor(Console::LIGHT_GREEN);
                cout << setw(15) << "ONLINE";
            }
            else {
                Console::setColor(Console::LIGHT_RED);
                cout << setw(15) << "OFFLINE";
            }

            Console::setColor(Console::WHITE);
            cout << setw(15) << firewalls[i]->getBlockedAttempts()
                << setw(10) << firewalls[i]->getSecurityRulesCount() << endl;

            if (firewalls[i]->getPowerStatus()) {
                totalBlocks += firewalls[i]->getBlockedAttempts();
                totalRules += firewalls[i]->getSecurityRulesCount();
            }
        }

        cout << string(60, '-') << endl;
        cout << left << setw(35) << "Totals (online devices only):"
            << totalBlocks << " blocks, " << totalRules << " rules\n";

        Console::reset();
    }

    void viewTopology() {
        Console::clear();
        Console::drawHeader("NETWORK TOPOLOGY");

        if (devices.isEmpty()) {
            Console::showInfo("No devices in the network");
            return;
        }

        SimpleArray<string> deviceNames;
        for (int i = 0; i < devices.getSize(); i++) {
            deviceNames.push_back(devices[i]->getName() + " (" + devices[i]->getType() + ")");
        }

        Console::drawNetworkTopology(deviceNames);
    }

    void adminMenu() {
        if (!authenticateAdmin()) {
            pressEnterToContinue();
            return;
        }

        while (true) {
            Console::clear();
            Console::drawHeader("ADMIN FUNCTIONS");

            SimpleArray<string> menu;
            menu.push_back("View System Logs");
            menu.push_back("Clear Logs");
            menu.push_back("Backup Configuration");
            menu.push_back("Restore Configuration");
            menu.push_back("Change Admin Password");
            menu.push_back("Reset Simulator");
            menu.push_back("Back to Main Menu");

            Console::drawMenuBox(menu);

            string choice = getValidInput("Select option (1-7)", "1", validatePositiveNumber);
            int option = stoi(choice);

            switch (option) {
            case 1: Logger::viewLog(); break;
            case 2: Logger::clearLog(); break;
            case 3: backupConfig(); break;
            case 4: restoreConfig(); break;
            case 5: changeAdminPassword(); break;
            case 6: resetSimulator(); break;
            case 7: return;
            default: Console::showError("Invalid option"); break;
            }

            pressEnterToContinue();
        }
    }

    void backupConfig() {
        // Save to file
        ofstream outFile(CONFIG_FILE);
        if (outFile.is_open()) {
            outFile << "NETWORK_CONFIG_VERSION=1.0\n";
            outFile << "TOTAL_DEVICES=" << devices.getSize() << "\n";

            for (int i = 0; i < devices.getSize(); i++) {
                outFile << devices[i]->toFileString() << "\n";
            }

            outFile.close();
            Console::showSuccess("Configuration saved to " + CONFIG_FILE);
            Logger::log("INFO: Configuration backed up to " + CONFIG_FILE);
        }
        else {
            Console::showError("Failed to save configuration");
            Logger::log("ERROR: Failed to backup configuration");
        }

        // Save to database
        Console::drawSubHeader("DATABASE BACKUP");
        string choice = getValidInput("Backup to database? (y/n)", "y");
        if (choice == "y" || choice == "Y") {
            if (connectToDatabase()) {
                createDatabaseTable();
                saveToDatabase();
            }
        }
    }

    void restoreConfig() {
        ifstream inFile(CONFIG_FILE);
        if (!inFile.is_open()) {
            Console::showError("No configuration file found");
            return;
        }

        // Clear existing devices
        for (int i = 0; i < devices.getSize(); i++) {
            delete devices[i];
        }
        devices.clear();

        string line;
        bool versionChecked = false;

        while (getline(inFile, line)) {
            if (!versionChecked) {
                if (line.find("NETWORK_CONFIG_VERSION") == string::npos) {
                    Console::showError("Invalid configuration file format");
                    Logger::log("ERROR: Invalid config file format during restore");
                    return;
                }
                versionChecked = true;
                continue;
            }

            if (line.find("TOTAL_DEVICES") != string::npos) {
                continue; // We'll process devices regardless of this count
            }

            // Parse device data
            size_t typeEnd = line.find(',');
            if (typeEnd == string::npos) continue;

            string type = line.substr(0, typeEnd);
            NetworkDevice* newDevice = nullptr;

            if (type == "Router") {
                newDevice = new Router("temp", "temp", "temp");
            }
            else if (type == "Switch") {
                newDevice = new Switch("temp", 1, "temp", "temp");
            }
            else if (type == "Firewall") {
                newDevice = new Firewall("temp", "temp", "temp");
            }

            if (newDevice) {
                newDevice->fromFileString(line);
                devices.push_back(newDevice);
            }
        }

        inFile.close();
        Console::showSuccess("Configuration restored from " + CONFIG_FILE);
        Logger::log("INFO: Configuration restored from " + CONFIG_FILE);
        Console::drawSubHeader("DATABASE RESTORE");
        string choice = getValidInput("Restore from database? (y/n)", "n");
        if (choice == "y" || choice == "Y") {
            if (connectToDatabase()) {
                if (dbConnector.executeQuery("SELECT * FROM NetworkDevices")) {
                    auto results = dbConnector.fetchResults();
                    if (!results.empty()) {
                        // Clear existing devices
                        for (int i = 0; i < devices.getSize(); i++) {
                            delete devices[i];
                        }
                        devices.clear();

                        // Create devices from database
                        for (auto& row : results) {
                            string type = row["DeviceType"];
                            NetworkDevice* newDevice = nullptr;

                            if (type == "Router") {
                                newDevice = new Router("temp", "temp", "temp");
                            }
                            else if (type == "Switch") {
                                newDevice = new Switch("temp", 1, "temp", "temp");
                            }
                            else if (type == "Firewall") {
                                newDevice = new Firewall("temp", "temp", "temp");
                            }

                            if (newDevice) {
                                newDevice->fromFileString(row["FullDeviceData"]);
                                devices.push_back(newDevice);
                            }
                        }
                        Console::showSuccess("Restored " + to_string(devices.getSize()) + " devices from database");
                    }
                }
            }
        }
    }

    void changeAdminPassword() {
        string newPass = getValidInput("Enter new admin password", "", validateNotEmpty);
        string confirmPass = getValidInput("Confirm new password", "", validateNotEmpty);

        if (newPass == confirmPass) {
            adminPassword = newPass;
            Console::showSuccess("Admin password changed successfully");
            Logger::log("INFO: Admin password changed");
        }
        else {
            Console::showError("Passwords do not match");
        }
    }

    void resetSimulator() {
        string confirm = getValidInput("Are you sure you want to reset? (y/n)", "n");
        if (tolower(confirm[0]) == 'y') {
            for (int i = 0; i < devices.getSize(); i++) {
                delete devices[i];
            }
            devices.clear();
            Logger::clearLog();
            Console::showSuccess("Simulator has been reset");
            Logger::log("INFO: Simulator was reset by admin");
        }
    }

    void helpMenu() {
        while (true) {
            Console::clear();
            Console::drawHeader("HELP SYSTEM");

            SimpleArray<string> menu;
            menu.push_back("General Help");
            menu.push_back("Router Help");
            menu.push_back("Switch Help");
            menu.push_back("Firewall Help");
            menu.push_back("Admin Help");
            menu.push_back("Back to Main Menu");

            Console::drawMenuBox(menu);

            string choice = getValidInput("Select option (1-6)", "1", validatePositiveNumber);
            int option = stoi(choice);

            switch (option) {
            case 1: HelpSystem::showGeneralHelp(); break;
            case 2: HelpSystem::showDeviceHelp("Router"); break;
            case 3: HelpSystem::showDeviceHelp("Switch"); break;
            case 4: HelpSystem::showDeviceHelp("Firewall"); break;
            case 5: HelpSystem::showAdminHelp(); break;
            case 6: return;
            default: Console::showError("Invalid option"); break;
            }

            pressEnterToContinue();
        }
    }
};

// ========== Main Function ==========
int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    Console::clear();
    Console::setColor(Console::LIGHT_CYAN);
    cout << "=== ENTERPRISE NETWORK SIMULATOR ===" << endl;
    Console::setColor(Console::LIGHT_BLUE);
    cout << "Initializing system...";

    for (int i = 0; i <= 100; i += 10) {
        Console::drawProgressBar(static_cast<int>(i));
        Console::sleep(100);
    }

    NetworkSimulator simulator;
    simulator.run();

    return 0;
}
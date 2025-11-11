#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <fstream>
#include <algorithm>
#include <limits>
#define NOMINMAX
#include <windows.h>
#include <shlobj.h>

using namespace std;

// Set console color
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

// Clear console
void clearConsole() {
    system("cls");
}

// Display Mystic banner
void showBanner() {
    setColor(13); // Magenta
    cout << R"(
              $$\      $$\                       $$\     $$\            
              $$$\    $$$ |                      $$ |    \__|           
              $$$$\  $$$$ |$$\   $$\  $$$$$$$\ $$$$$$\   $$\  $$$$$$$\  
              $$\$$\$$ $$ |$$ |  $$ |$$  _____|\_$$  _|  $$ |$$  _____| 
              $$ \$$$  $$ |$$ |  $$ |\$$$$$$\    $$ |    $$ |$$ /       
              $$ |\$  /$$ |$$ |  $$ | \____$$\   $$ |$$\ $$ |$$ |       
              $$ | \_/ $$ |\$$$$$$$ |$$$$$$$  |  \$$$$  |$$ |\$$$$$$$\  
              \__|     \__| \____$$ |\_______/    \____/ \__| \_______| 
                           $$\   $$ |                                   
                           \$$$$$$  |                                   
                            \______/                
)" << endl;
    setColor(7); // Reset to white
    setColor(11); // Cyan
    cout << "           PortProxy Mapper by Mystic" << endl;
    setColor(7); // Reset to white
    cout << endl;
}

// Check if running as administrator
bool isAdmin() {
    BOOL isAdmin = FALSE;
    PSID adminGroup = NULL;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
    
    if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
        CheckTokenMembership(NULL, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }
    return isAdmin;
}

// Get config directory path
string getConfigDir() {
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, path))) {
        string configPath = string(path) + "\\Mystic Development";
        CreateDirectoryA(configPath.c_str(), NULL);
        return configPath;
    }
    return "";
}

// Get config file path
string getConfigFile() {
    return getConfigDir() + "\\config.ini";
}

// Load IP history from config
vector<string> loadIpHistory() {
    vector<string> ips;
    string configFile = getConfigFile();
    ifstream file(configFile);
    
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (!line.empty() && line.find("ip=") == 0) {
                string ip = line.substr(3);
                ips.push_back(ip);
            }
        }
        file.close();
    }
    
    return ips;
}

// Save IP history to config (keep only last 5)
void saveIpHistory(const string& newIp) {
    vector<string> ips = loadIpHistory();
    
    // Remove if already exists
    ips.erase(remove(ips.begin(), ips.end(), newIp), ips.end());
    
    // Add to front
    ips.insert(ips.begin(), newIp);
    
    // Keep only last 5
    if (ips.size() > 5) {
        ips.resize(5);
    }
    
    // Save to file
    string configFile = getConfigFile();
    ofstream file(configFile);
    if (file.is_open()) {
        for (const string& ip : ips) {
            file << "ip=" << ip << endl;
        }
        file.close();
    }
}

// Execute command and capture output
string executeCommand(const string& cmd) {
    string result = "";
    char buffer[128];
    FILE* pipe = _popen(cmd.c_str(), "r");
    if (!pipe) return "ERROR";
    
    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        result += buffer;
    }
    _pclose(pipe);
    return result;
}

// Parse portproxy list
vector<pair<string, string>> parsePortProxies() {
    vector<pair<string, string>> proxies;
    string output = executeCommand("netsh interface portproxy show all");
    
    istringstream stream(output);
    string line;
    bool dataSection = false;
    
    while (getline(stream, line)) {
        if (line.find("---") != string::npos) {
            dataSection = true;
            continue;
        }
        
        if (dataSection && !line.empty()) {
            istringstream lineStream(line);
            string listenAddr, listenPort, connectAddr, connectPort;
            lineStream >> listenAddr >> listenPort >> connectAddr >> connectPort;
            
            if (!listenAddr.empty() && !listenPort.empty()) {
                string proxy = listenAddr + ":" + listenPort;
                string target = connectAddr + ":" + connectPort;
                proxies.push_back({proxy, target});
            }
        }
    }
    
    return proxies;
}

void createProxy() {
    clearConsole();
    showBanner();
    
    string port, ip = "172.26.118.149";
    
    setColor(10); // Green
    cout << "=== Create New Port Proxy ===" << endl;
    setColor(7); // Reset
    cout << "Enter port number: ";
    cin >> port;
    cin.ignore();
    
    // Load IP history
    vector<string> ipHistory = loadIpHistory();
    
    if (ipHistory.empty()) {
        // First time - simple prompt
        cout << "Enter target IP (VM IP): ";
        string inputIp;
        getline(cin, inputIp);
        
        if (!inputIp.empty()) {
            ip = inputIp;
        }
    } else {
        // Show history
        setColor(14); // Yellow
        cout << "\nEnter target IP (choose from following or enter new):" << endl;
        setColor(7);
        
        for (size_t i = 0; i < ipHistory.size(); i++) {
            cout << (i + 1) << ". " << ipHistory[i] << endl;
        }
        
        cout << "\nEnter IP or number (press Enter for " << ipHistory[0] << "): ";
        string inputIp;
        getline(cin, inputIp);
        
        if (inputIp.empty()) {
            // Use most recent
            ip = ipHistory[0];
        } else if (inputIp.length() == 1 && isdigit(inputIp[0])) {
            // User selected a number
            int choice = inputIp[0] - '0';
            if (choice >= 1 && choice <= (int)ipHistory.size()) {
                ip = ipHistory[choice - 1];
            } else {
                ip = inputIp;
            }
        } else {
            // User entered new IP
            ip = inputIp;
        }
    }
    
    // Save IP to history
    saveIpHistory(ip);
    
    setColor(14); // Yellow
    cout << "\nCreating proxy: 0.0.0.0:" << port << " -> " << ip << ":" << port << endl;
    setColor(7);
    
    // Create portproxy rule
    string proxyCmd = "netsh interface portproxy add v4tov4 listenaddress=0.0.0.0 listenport=" + 
                      port + " connectaddress=" + ip + " connectport=" + port;
    system(proxyCmd.c_str());
    
    // Add firewall rule
    string fwCmd = "netsh advfirewall firewall add rule name=\"PortProxy_" + port + 
                   "\" protocol=TCP dir=in localport=" + port + " action=allow";
    system(fwCmd.c_str());
    
    setColor(10); // Green
    cout << "\n[+] Port proxy and firewall rule created successfully!" << endl;
    setColor(7);
}

void deleteProxy() {
    clearConsole();
    showBanner();
    
    setColor(12); // Red
    cout << "=== Delete Port Proxy ===" << endl;
    setColor(7);
    
    vector<pair<string, string>> proxies = parsePortProxies();
    
    if (proxies.empty()) {
        cout << "No port proxies found." << endl;
        return;
    }
    
    cout << "\nCurrent port proxies:" << endl;
    for (size_t i = 0; i < proxies.size(); i++) {
        cout << (i + 1) << ". " << proxies[i].first << " -> " << proxies[i].second << endl;
    }
    
    cout << "\nSelect number to delete (0 to cancel): ";
    int choice;
    cin >> choice;
    
    if (choice < 1 || choice > (int)proxies.size()) {
        cout << "Cancelled." << endl;
        return;
    }
    
    // Parse the selected proxy
    string proxyStr = proxies[choice - 1].first;
    size_t colonPos = proxyStr.find(':');
    string listenAddr = proxyStr.substr(0, colonPos);
    string listenPort = proxyStr.substr(colonPos + 1);
    
    setColor(14); // Yellow
    cout << "\nDeleting proxy: " << proxyStr << endl;
    setColor(7);
    
    // Delete portproxy rule
    string delProxyCmd = "netsh interface portproxy delete v4tov4 listenaddress=" + 
                         listenAddr + " listenport=" + listenPort;
    system(delProxyCmd.c_str());
    
    // Delete firewall rule
    string delFwCmd = "netsh advfirewall firewall delete rule name=\"PortProxy_" + listenPort + "\"";
    system(delFwCmd.c_str());
    
    setColor(10); // Green
    cout << "\n[+] Port proxy and firewall rule deleted successfully!" << endl;
    setColor(7);
}

int main() {
    // Set console title
    SetConsoleTitle(TEXT("PortProxy Mapper by Mystic"));
    
    // Check admin privileges
    if (!isAdmin()) {
        setColor(12); // Red
        cout << "ERROR: This program requires Administrator privileges!" << endl;
        cout << "Please run as Administrator." << endl;
        setColor(7);
        system("pause");
        return 1;
    }
    
    while (true) {
        clearConsole();
        showBanner();
        
        setColor(11); // Cyan
        cout << "========================================" << endl;
        cout << "           MAIN MENU" << endl;
        cout << "========================================" << endl;
        setColor(7);
        cout << "1. Create new port proxy" << endl;
        cout << "2. Delete port proxy" << endl;
        cout << "3. Exit" << endl;
        setColor(11);
        cout << "========================================" << endl;
        setColor(7);
        cout << "Choose option (1-3): ";
        
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1:
                createProxy();
                break;
            case 2:
                deleteProxy();
                break;
            case 3:
                clearConsole();
                showBanner();
                setColor(13); // Magenta
                cout << "Exiting Port Proxy Manager. Goodbye!" << endl;
                setColor(7);
                Sleep(1000);
                return 0;
            default:
                setColor(12); // Red
                cout << "\n[!] Invalid option. Please choose 1, 2, or 3." << endl;
                setColor(7);
        }
        
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }
    
    return 0;
}

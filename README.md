# Port Proxy Manager

<div align="center">

```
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
```

**A powerful Windows console application for managing port forwarding rules**

[![Platform](https://img.shields.io/badge/platform-Windows-blue.svg)](https://www.microsoft.com/windows)
[![Language](https://img.shields.io/badge/language-C++-00599C.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

</div>

---

## 🚀 Overview

Port Proxy Manager is a feature-rich C++ console application that simplifies the management of Windows port forwarding (portproxy) rules. With an intuitive menu-driven interface and colorful output, it makes network configuration accessible and efficient.

## ✨ Features

### 🔧 Port Proxy Management
- **Create Port Proxies**: Forward traffic from your Windows host to any target IP and port
- **Delete Port Proxies**: Remove existing forwarding rules with a simple numbered selection
- **Automatic Firewall Rules**: Automatically creates and removes corresponding Windows Firewall rules

### 🎨 User Experience
- **Colorful Interface**: Eye-catching Mystic ASCII art banner with color-coded output
- **Smart IP History**: Remembers your last 5 used IPs for quick selection
- **Clean Navigation**: Clear console between pages for a smooth experience
- **Single-Key Actions**: Streamlined input handling for efficiency

### 💾 Configuration Management
- **Persistent History**: Stores recent IPs in `%LOCALAPPDATA%\Mystic Development\config.ini`
- **Quick Selection**: Choose from recent IPs by number or enter a new one
- **Auto-Save**: Automatically updates history with each use

## 🎯 Use Cases

- **Virtual Machine Networking**: Forward ports to VMs (Hyper-V, VMware, VirtualBox)
- **WSL2 Port Forwarding**: Access WSL2 services from your local network
- **Development Servers**: Expose local development servers to other devices
- **Container Networking**: Forward ports to Docker or Podman containers
- **Remote Access**: Set up port forwarding for remote desktop, SSH, or web services
- **Testing & Debugging**: Quickly create temporary port forwards for testing

## 📋 Requirements

- **Operating System**: Windows 10/11 or Windows Server 2016+
- **Privileges**: Administrator rights (required for netsh and firewall commands)
- **Compiler**: Visual Studio 2019+ or g++ (MinGW/MSYS2)

## 🔨 Compilation

### Option 1: Visual Studio IDE
1. Open `portproxy_manager.sln` in Visual Studio
2. Select **Release** configuration and **x64** platform
3. Press **Ctrl+Shift+B** or go to **Build → Build Solution**
4. Find the executable at `x64\Release\portproxy_manager.exe`

### Option 2: Visual Studio Developer Command Prompt
```cmd
msbuild portproxy_manager.sln /p:Configuration=Release /p:Platform=x64
```

### Option 3: MinGW/MSYS2
```cmd
g++ -o portproxy_manager.exe portproxy_manager.cpp -lshlwapi -static
```

## 📖 Usage

### Getting Started
1. **Run as Administrator** (right-click → Run as administrator)
2. The Mystic banner will appear with the main menu
3. Choose from the available options

### Main Menu Options
```
1. Create new port proxy
2. Delete port proxy
3. Exit
```

### Creating a Port Proxy

**First Time:**
```
Enter port number: 8000
Enter target IP: 192.168.1.100
Creating proxy: 0.0.0.0:8000 -> 192.168.1.100:8000
[+] Port proxy and firewall rule created successfully!
```

**With History:**
```
Enter port number: 8080
Enter target IP (choose from following or enter new):
1. 192.168.1.100
2. 172.26.118.149
3. 10.0.0.50

Enter IP or number (press Enter for 192.168.1.100): 2
Creating proxy: 0.0.0.0:8080 -> 172.26.118.149:8080
[+] Port proxy and firewall rule created successfully!
```

### Deleting a Port Proxy
```
Current port proxies:
1. 0.0.0.0:8000 -> 192.168.1.100:8000
2. 0.0.0.0:8080 -> 172.26.118.149:8080

Select number to delete (0 to cancel): 1
Deleting proxy: 0.0.0.0:8000
[+] Port proxy and firewall rule deleted successfully!
```

## 🔍 How It Works

- **Built-in Windows Feature**: Uses `netsh interface portproxy` for TCP port forwarding
- **Firewall Integration**: Automatically manages Windows Firewall rules
- **Persistent Rules**: Port proxies survive system reboots
- **No External Dependencies**: Pure Windows API implementation

## 📁 File Structure

```
PortProxy/
├── portproxy_manager.cpp       # Main source code
├── portproxy_manager.sln       # Visual Studio solution
├── portproxy_manager.vcxproj   # Visual Studio project
├── compile_and_run.bat         # Quick compile script
└── README.md                   # This file
```

## 🎨 Color Scheme

- **Magenta**: Mystic banner and branding
- **Cyan**: Menu headers and titles
- **Green**: Success messages
- **Red**: Error messages and delete operations
- **Yellow**: Action descriptions and warnings

## 📝 Configuration

Configuration is stored at:
```
%LOCALAPPDATA%\Mystic Development\config.ini
```

Format:
```ini
ip=192.168.1.100
ip=172.26.118.149
ip=10.0.0.50
```

## ⚠️ Important Notes

- **Administrator Required**: The application must run with elevated privileges
- **Firewall Rules**: Named as `PortProxy_[port]` for easy identification
- **Persistent Rules**: Port proxies remain active after reboot
- **TCP Only**: Currently supports TCP port forwarding only

### 🛡️ Antivirus False Positives

Some antivirus software may flag this application as suspicious. This is a **false positive** and is common for system administration tools because:

- The program requires Administrator privileges
- It modifies Windows Firewall rules
- It executes system commands (netsh)

**This is legitimate software.** You can:
- Review the source code (it's open source!)
- Compile it yourself from source
- Add an exception in your antivirus software
- Submit the file to your antivirus vendor as a false positive

**Why it's safe:**
- ✅ Open source - all code is visible
- ✅ No network connections except local system commands
- ✅ No data collection or telemetry
- ✅ Uses only built-in Windows features (netsh)
- ✅ Stores only IP history locally in AppData

## 🤝 Contributing

Contributions are welcome! Feel free to:
- Report bugs
- Suggest new features
- Submit pull requests
- Improve documentation

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👤 Author

**Mystic Development**

---

<div align="center">

Made with ❤️ by Mystic

</div>
